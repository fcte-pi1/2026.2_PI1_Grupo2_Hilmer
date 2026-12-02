// Simulação da reta num corredor com o controle do explorar (Pid e centralização do
// firmware), saindo de uma curva com o rumo torto. Rodar com:
//   pio test -e native -f test_simulacao_reta
//
// Modelo (ciclos de 10 ms, como no explorar):
//   - y: quanto o robô está à direita do centro, em mm. Colado na parede com y >= 27,7.
//   - theta: rumo real em relação ao corredor, graus (positivo: virado para a esquerda).
//     dy/dt = -v * sin(theta).
//   - giroscópio: mede theta + erro_curva (o "reto" do robô aponta errado depois da curva).
//   - sensores: esquerda = 22 + y; direita = 46 - y, mas achata perto da parede (colado
//     lia ~40): direita = 46 - 0,25 * y para y > 0.
//   - rodas: velocidade 540 mm/s por unidade de comando; giro 366 graus/s por unidade de
//     diferença entre as rodas (medido com o comando "g": 0,38 x 2 deu 167 graus em 0,6 s).
#include <unity.h>

#include <cmath>
#include <cstdio>

#include "navegacao/centralizacao.h"
#include "navegacao/pid.h"

void setUp() {}
void tearDown() {}

// Constantes do explorar.
static const float VELOCIDADE_RETA = 0.26f;
static const float FILTRO_CENTRO = 0.2f;
static const CalibracaoCentro CENTRO = {22.0f, 46.0f, 100, 0.5f, 10.0f, 15.0f, 20.0f};
static const float FOLGA_MM = 27.7f;
static const float CELULA_MM = 180.0f;

struct ResultadoReta {
    float y_final;
    float y_max;
    float theta_final;
    float y_min;
};

// "ganho_realinhamento": 0 desliga (como hoje).
// "abertura_mm" > 0: no meio de cada célula (de 30% a 70%) a esquerda lê esse valor em
// vez da parede (abertura ou quina vista na diagonal, abaixo do limiar de 100).
static ResultadoReta simular(float erro_curva_graus, float y_inicial, int celulas,
                             float ganho_realinhamento, float ajuste_max = 15.0f,
                             const CalibracaoCentro &cal = CENTRO, float abertura_mm = 0.0f) {
    const float dt = 0.01f;
    Pid pid(0.02f, 0.0f, 0.001f, dt, 0.2f);
    float y = y_inicial;
    // O robô acha que está reto (rumo = giroscópio), mas está erro_curva para a direita
    // do corredor.
    float theta = -erro_curva_graus;
    float giro_offset = erro_curva_graus;  // giroscópio = theta + offset
    float rumo = theta + giro_offset;       // = 0: o "reto" do robô
    float inclinacao_f = 0.0f;
    float ajuste = 0.0f;
    ResultadoReta r = {y, y, theta, y};
    for (int c = 0; c < celulas; c++) {
        pid.zerar();
        inclinacao_f = 0.0f;
        ajuste = 0.0f;
        float andou = 0.0f;
        while (andou < CELULA_MM) {
            float esquerda = 22.0f + y;
            float direita = y > 0 ? 46.0f - 0.25f * y : 46.0f - y;
            if (esquerda < 0) esquerda = 0;
            if (abertura_mm > 0.0f && andou > 0.3f * CELULA_MM && andou < 0.7f * CELULA_MM) {
                esquerda = abertura_mm;
            }
            float incl = centralizacao_inclinacao((uint16_t)lroundf(esquerda),
                                                  (uint16_t)lroundf(direita), cal);
            inclinacao_f += FILTRO_CENTRO * (incl - inclinacao_f);
            if (ganho_realinhamento > 0.0f &&
                centralizacao_pode_realinhar((uint16_t)lroundf(esquerda),
                                             (uint16_t)lroundf(direita), cal, 20.0f)) {
                rumo = centralizacao_realinhar(rumo, inclinacao_f, dt, ganho_realinhamento, ajuste,
                                               ajuste_max);
            }
            float angulo = theta + giro_offset;
            float correcao = pid.atualizar(rumo + inclinacao_f, angulo);
            float ve = VELOCIDADE_RETA - correcao, vd = VELOCIDADE_RETA + correcao;
            float v = 540.0f * 0.5f * (ve + vd);
            theta += 366.0f * 0.5f * (vd - ve) * dt;
            // Encostado: a parede não deixa passar.
            y -= v * sinf(theta * 3.14159265f / 180.0f) * dt;
            if (y > FOLGA_MM) y = FOLGA_MM;
            if (y < -FOLGA_MM) y = -FOLGA_MM;
            andou += v * cosf(theta * 3.14159265f / 180.0f) * dt;
            if (y > r.y_max) r.y_max = y;
            if (y < r.y_min) r.y_min = y;
        }
    }
    r.y_final = y;
    r.theta_final = theta;
    return r;
}

void test_sem_erro_de_curva_fica_no_centro() {
    ResultadoReta a = simular(0.0f, 0.0f, 3, 0.0f);
    ResultadoReta b = simular(0.0f, 0.0f, 3, 1.5f);
    TEST_ASSERT_FLOAT_WITHIN(2.0f, 0.0f, a.y_final);
    TEST_ASSERT_FLOAT_WITHIN(2.0f, 0.0f, b.y_final);
}

void test_curva_torta_sem_e_com_realinhamento() {
    const float erros[] = {5.0f, 8.0f, 12.0f};
    for (float e : erros) {
        ResultadoReta sem = simular(e, 8.0f, 3, 0.0f);
        ResultadoReta com = simular(e, 8.0f, 3, 1.5f);
        printf("  curva %4.1f graus torta: sem realinhar y final %5.1f mm (máx %5.1f), "
               "com realinhar %5.1f mm (máx %5.1f)  [colado = 27,7]\n",
               e, sem.y_final, sem.y_max, com.y_final, com.y_max);
        // Com o realinhamento, termina perto do centro e longe da parede.
        TEST_ASSERT_TRUE(fabsf(com.y_final) < 8.0f);
        TEST_ASSERT_TRUE(com.y_max < FOLGA_MM - 5.0f);
        TEST_ASSERT_TRUE(fabsf(com.y_final) < fabsf(sem.y_final));
    }
}


// Robô só deslocado (rumo certo, curva perfeita): o realinhamento não pode ensinar um rumo
// errado e fazer o robô ziguezaguear nas células seguintes.
void test_so_deslocado_nao_piora() {
    const float deslocamentos[] = {-15.0f, 10.0f, 20.0f};
    for (float y0 : deslocamentos) {
        ResultadoReta sem = simular(0.0f, y0, 4, 0.0f);
        ResultadoReta com = simular(0.0f, y0, 4, 1.5f);
        printf("  só deslocado %+5.1f mm: sem realinhar y final %5.1f, com realinhar %5.1f, "
               "rumo final %+4.1f graus\n",
               y0, sem.y_final, com.y_final, com.theta_final);
        TEST_ASSERT_TRUE(fabsf(com.y_final) < 6.0f);
        TEST_ASSERT_TRUE(fabsf(com.theta_final) < 4.0f);
    }
}

// Diagnóstico de 01/12: aberturas lidas a 70-98 mm do lado esquerdo jogavam o robô contra
// a parede da esquerda (esquerda a 2 mm). Com desvio_max_mm = 35, a leitura é ignorada.
void test_abertura_na_esquerda_nao_joga_contra_a_parede() {
    CalibracaoCentro novo = CENTRO;
    novo.desvio_max_mm = 35.0f;
    const float aberturas[] = {70.0f, 85.0f, 98.0f};
    for (float a : aberturas) {
        ResultadoReta antes = simular(0.0f, 0.0f, 3, 1.5f, 15.0f, CENTRO, a);
        ResultadoReta depois = simular(0.0f, 0.0f, 3, 1.5f, 15.0f, novo, a);
        printf("  abertura lida a %3.0f mm: antes y min %6.1f mm, depois y min %6.1f mm"
               "  [colado = -27,7]\n", a, antes.y_min, depois.y_min);
        TEST_ASSERT_TRUE(depois.y_min > -10.0f);
        TEST_ASSERT_TRUE(depois.y_min > antes.y_min);
    }
}

int main() {
    UNITY_BEGIN();
    RUN_TEST(test_sem_erro_de_curva_fica_no_centro);
    RUN_TEST(test_curva_torta_sem_e_com_realinhamento);
    RUN_TEST(test_so_deslocado_nao_piora);
    RUN_TEST(test_abertura_na_esquerda_nao_joga_contra_a_parede);
    return UNITY_END();
}
