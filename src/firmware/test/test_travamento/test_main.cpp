// Testes do detector de travamento na reta.
// Rodar com: pio test -e native -f test_travamento
#include <unity.h>

#include <cstdio>

#include "navegacao/travamento.h"

void setUp() {}
void tearDown() {}

// Janela de 400 ms, 60 contagens mínimas, carência de 300 ms (como no explorar).
static DetectorTravamento novo() { return DetectorTravamento(400, 60, 300); }

void test_andando_normal_nao_trava() {
    DetectorTravamento d = novo();
    d.reiniciar(0, 0);
    // ~1500 contagens/s, ciclos de 10 ms.
    for (uint32_t t = 0; t <= 3000; t += 10) {
        TEST_ASSERT_FALSE(d.atualizar(t, (int32_t)(t * 3 / 2)));
    }
}

void test_parado_contra_a_parede_trava() {
    DetectorTravamento d = novo();
    d.reiniciar(0, 0);
    bool travou = false;
    uint32_t quando = 0;
    for (uint32_t t = 0; t <= 2000 && !travou; t += 10) {
        // Andou até 500 ms e encostou: a contagem para em 750.
        int32_t c = t < 500 ? (int32_t)(t * 3 / 2) : 750;
        if (d.atualizar(t, c)) {
            travou = true;
            quando = t;
        }
    }
    TEST_ASSERT_TRUE(travou);
    // Trava cerca de 400 ms depois de parar de andar.
    TEST_ASSERT_UINT32_WITHIN(60, 900, quando);
}

void test_carencia_no_arranque() {
    DetectorTravamento d = novo();
    d.reiniciar(1000, 0);
    // Parado nos primeiros 300 ms (a roda ainda vencendo a inércia): não conta.
    for (uint32_t t = 1000; t < 1300; t += 10) {
        TEST_ASSERT_FALSE(d.atualizar(t, 0));
    }
}

void test_quase_parado_tambem_trava() {
    DetectorTravamento d = novo();
    d.reiniciar(0, 0);
    bool travou = false;
    // Arrastando: 50 contagens/s (menos de 60 em 400 ms).
    for (uint32_t t = 0; t <= 2000 && !travou; t += 10) {
        travou = d.atualizar(t, (int32_t)(t / 20));
    }
    TEST_ASSERT_TRUE(travou);
}

void test_depois_de_travar_recomeca() {
    DetectorTravamento d = novo();
    d.reiniciar(0, 0);
    uint32_t t = 0;
    while (!d.atualizar(t, 0)) {
        t += 10;
    }
    // Logo depois não avisa de novo; só depois de outra janela sem progresso.
    TEST_ASSERT_FALSE(d.atualizar(t + 10, 0));
    bool de_novo = false;
    for (uint32_t k = t + 20; k <= t + 500 && !de_novo; k += 10) {
        de_novo = d.atualizar(k, 0);
    }
    TEST_ASSERT_TRUE(de_novo);
}


void test_primeiro_impulso_depois_re() {
    DetectorTravamento d = novo();
    d.reiniciar(0, 0);
    // Preso de verdade: contagem parada em 500.
    DetectorTravamento::Acao primeira = DetectorTravamento::SEGUE, segunda = DetectorTravamento::SEGUE;
    uint32_t t = 0;
    for (; t <= 3000 && primeira == DetectorTravamento::SEGUE; t += 10) {
        primeira = d.decidir(t, t < 400 ? (int32_t)(t * 5 / 4) : 500);
    }
    TEST_ASSERT_EQUAL(DetectorTravamento::IMPULSO, primeira);
    for (; t <= 3000 && segunda == DetectorTravamento::SEGUE; t += 10) {
        segunda = d.decidir(t, 500);
    }
    TEST_ASSERT_EQUAL(DetectorTravamento::RE, segunda);
}

void test_impulso_resolve_sem_re() {
    DetectorTravamento d = novo();
    d.reiniciar(0, 0);
    uint32_t t = 0;
    DetectorTravamento::Acao a = DetectorTravamento::SEGUE;
    // Perdeu força em 500.
    for (; t <= 3000 && a == DetectorTravamento::SEGUE; t += 10) {
        a = d.decidir(t, t < 400 ? (int32_t)(t * 5 / 4) : 500);
    }
    TEST_ASSERT_EQUAL(DetectorTravamento::IMPULSO, a);
    // Depois do impulso volta a andar: nunca dá ré.
    int32_t c = 500;
    for (uint32_t k = t; k <= t + 3000; k += 10) {
        c += 12;
        TEST_ASSERT_NOT_EQUAL(DetectorTravamento::RE, d.decidir(k, c));
    }
    // E se perder força de novo mais tarde, começa outra vez pelo impulso.
    DetectorTravamento::Acao b = DetectorTravamento::SEGUE;
    for (uint32_t k = t + 3010; k <= t + 5000 && b == DetectorTravamento::SEGUE; k += 10) {
        b = d.decidir(k, c);
    }
    TEST_ASSERT_EQUAL(DetectorTravamento::IMPULSO, b);
}


// ---------------------------------------------------------------------------
// Simulação da reta (ciclos de 10 ms, como no explorar). Modelo simples: a roda anda
// ~1100 contagens/s na velocidade da reta; num trecho de "atrito" ela perde força e fica
// a ~40 contagens/s até receber um impulso de arranque (80 ms), que a tira de lá; "preso"
// é parede ou quina: nem o impulso tira. A política é a do explorar: IMPULSO reinicia o
// impulso de arranque; RE dá ré curta (o teste só conta).
struct ResultadoReta {
    int impulsos;
    int res;
    int32_t contagem_final;
};

enum Cenario { NORMAL, PERDE_FORCA, PRESO };

static ResultadoReta simular_reta(Cenario cenario, int32_t alvo) {
    DetectorTravamento d = novo();
    d.reiniciar(0, 0);
    ResultadoReta r = {0, 0, 0};
    float contagem = 0.0f;
    uint32_t impulso_ate = 80;  // o arranque já começa com impulso
    bool sem_forca = false;
    for (uint32_t t = 0; t <= 8000 && contagem < alvo; t += 10) {
        bool impulso = t < impulso_ate;
        // Trecho difícil entre 500 e 900 contagens.
        bool no_trecho = contagem >= 500 && contagem < 900;
        if (cenario == PERDE_FORCA && no_trecho && !impulso) {
            sem_forca = true;
        }
        float por_ms;
        if (cenario == PRESO && contagem >= 500) {
            por_ms = 0.0f;  // encostado: não anda nem com impulso
        } else if (impulso) {
            por_ms = 1.8f;
            sem_forca = false;  // o impulso tira a roda do atrito
        } else if (sem_forca) {
            por_ms = 0.04f;
        } else {
            por_ms = 1.1f;
        }
        contagem += por_ms * 10;
        DetectorTravamento::Acao a = d.decidir(t, (int32_t)contagem);
        if (a == DetectorTravamento::IMPULSO) {
            r.impulsos++;
            impulso_ate = t + 80;
        } else if (a == DetectorTravamento::RE) {
            r.res++;
            if (cenario == PRESO) {
                break;  // no explorar: ré e retoma; aqui basta saber que recuou
            }
        }
    }
    r.contagem_final = (int32_t)contagem;
    return r;
}

void test_simulacao_reta_normal() {
    ResultadoReta r = simular_reta(NORMAL, 1415);
    TEST_ASSERT_EQUAL(0, r.impulsos);
    TEST_ASSERT_EQUAL(0, r.res);
    TEST_ASSERT_TRUE(r.contagem_final >= 1415);
}

void test_simulacao_reta_perde_forca_sem_re() {
    ResultadoReta r = simular_reta(PERDE_FORCA, 1415);
    printf("  perdeu força: %d impulso(s), %d ré(s), chegou a %ld de 1415\n", r.impulsos,
           r.res, (long)r.contagem_final);
    TEST_ASSERT_TRUE(r.impulsos >= 1);
    TEST_ASSERT_EQUAL(0, r.res);  // antes: ré (o "vai para a frente e volta")
    TEST_ASSERT_TRUE(r.contagem_final >= 1415);
}

void test_simulacao_reta_presa_da_re() {
    ResultadoReta r = simular_reta(PRESO, 1415);
    printf("  preso: %d impulso(s), %d ré(s)\n", r.impulsos, r.res);
    TEST_ASSERT_EQUAL(1, r.impulsos);
    TEST_ASSERT_EQUAL(1, r.res);
}

void test_reforco_sobe_devagar_e_desce_rapido() {
    // Parado: sobe 0,3 por segundo.
    TEST_ASSERT_FLOAT_WITHIN(0.001f, 0.03f, reforco_reta(0.0f, 0.0f, 800.0f, 0.3f, 0.12f, 0.1f));
    // Metade do alvo: metade disso.
    TEST_ASSERT_FLOAT_WITHIN(0.001f, 0.015f, reforco_reta(0.0f, 400.0f, 800.0f, 0.3f, 0.12f, 0.1f));
    // Andando normal (acima do alvo): não sobe, e um reforço que sobrou desce.
    TEST_ASSERT_EQUAL_FLOAT(0.0f, reforco_reta(0.0f, 1100.0f, 800.0f, 0.3f, 0.12f, 0.1f));
    TEST_ASSERT_TRUE(reforco_reta(0.10f, 1100.0f, 800.0f, 0.3f, 0.12f, 0.1f) < 0.10f);
    // Limite.
    TEST_ASSERT_EQUAL_FLOAT(0.12f, reforco_reta(0.11f, 0.0f, 800.0f, 0.3f, 0.12f, 0.1f));
}

void test_re_com_lados_abertos_vai_para_o_lado_do_rumo() {
    TEST_ASSERT_EQUAL_FLOAT(1.0f, sentido_re_lados_abertos(6.0f, 2.0f));
    TEST_ASSERT_EQUAL_FLOAT(-1.0f, sentido_re_lados_abertos(-6.0f, 2.0f));
    TEST_ASSERT_EQUAL_FLOAT(0.0f, sentido_re_lados_abertos(1.0f, 2.0f));
}

// Robô andando uma célula (1400 contagens) a 0,26 com o reforço do explorar. A roda só
// gira com o comando acima de "zona_morta" (atrito; bateria baixa = zona maior):
// velocidade = 540 mm/s x (comando - zona), 7,78 contagens por mm.
static float tempo_celula(float zona_morta, bool com_reforco, float &reforco_max) {
    const float dt = 0.01f;
    float reforco = 0.0f, contagem = 0.0f, t = 0.0f, janela_t = 0.0f, janela_c = 0.0f;
    reforco_max = 0.0f;
    while (contagem < 1400.0f && t < 30.0f) {
        float comando = 0.26f + reforco;
        float v_mm = 540.0f * (comando - zona_morta);
        if (v_mm < 0.0f) v_mm = 0.0f;
        contagem += v_mm * 7.78f * dt;
        t += dt;
        if (com_reforco && t > 0.3f && t - janela_t >= 0.1f) {
            float v = (contagem - janela_c) / (t - janela_t);
            reforco = reforco_reta(reforco, v, 800.0f, 0.3f, 0.12f, t - janela_t);
            janela_t = t;
            janela_c = contagem;
        }
        if (reforco > reforco_max) reforco_max = reforco;
    }
    return t;
}

void test_simulacao_reforco_robo_fraco_e_normal() {
    const float zonas[] = {0.0f, 0.10f, 0.18f, 0.22f};
    for (float z : zonas) {
        float r_sem, r_com;
        float sem = tempo_celula(z, false, r_sem);
        float com = tempo_celula(z, true, r_com);
        printf("  atrito %.2f: sem reforço %5.2f s/célula, com reforço %5.2f s (reforço máx %.2f)\n",
               z, sem, com, r_com);
        if (z == 0.0f) {
            // Normal: o reforço não entra.
            TEST_ASSERT_EQUAL_FLOAT(0.0f, r_com);
        } else {
            TEST_ASSERT_TRUE(com < sem);
            TEST_ASSERT_TRUE(r_com <= 0.12f + 1e-6f);
        }
    }
}

int main() {
    UNITY_BEGIN();
    RUN_TEST(test_andando_normal_nao_trava);
    RUN_TEST(test_parado_contra_a_parede_trava);
    RUN_TEST(test_carencia_no_arranque);
    RUN_TEST(test_quase_parado_tambem_trava);
    RUN_TEST(test_depois_de_travar_recomeca);
    RUN_TEST(test_primeiro_impulso_depois_re);
    RUN_TEST(test_impulso_resolve_sem_re);
    RUN_TEST(test_simulacao_reta_normal);
    RUN_TEST(test_simulacao_reta_perde_forca_sem_re);
    RUN_TEST(test_simulacao_reta_presa_da_re);
    RUN_TEST(test_reforco_sobe_devagar_e_desce_rapido);
    RUN_TEST(test_re_com_lados_abertos_vai_para_o_lado_do_rumo);
    RUN_TEST(test_simulacao_reforco_robo_fraco_e_normal);
    return UNITY_END();
}
