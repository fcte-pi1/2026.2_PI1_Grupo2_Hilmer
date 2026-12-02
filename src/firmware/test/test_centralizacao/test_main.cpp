// Testes da centralização pelas paredes laterais. Rodar com: pio test -e native
#include <unity.h>

#include "navegacao/centralizacao.h"

void setUp() {}
void tearDown() {}

// Valores do robô: no centro, a esquerda lê 23 mm e a direita 44 mm.
static const CalibracaoCentro CAL = {23.0f, 44.0f, 100, 0.5f, 10.0f};

void test_no_centro_nao_inclina_com_duas_paredes() {
    float desvio;
    TEST_ASSERT_TRUE(centralizacao_desvio(23, 44, CAL, desvio));
    TEST_ASSERT_EQUAL_FLOAT(0.0f, desvio);
    TEST_ASSERT_EQUAL_FLOAT(0.0f, centralizacao_inclinacao(23, 44, CAL));
}

// Com a regra antiga (esquerda = direita), o centro de verdade dava 21 mm de erro.
void test_leituras_diferentes_no_centro_nao_sao_erro() {
    float desvio;
    centralizacao_desvio(23, 44, CAL, desvio);
    TEST_ASSERT_FLOAT_WITHIN(0.01f, 0.0f, desvio);
}

void test_robo_a_direita_inclina_para_a_esquerda() {
    float desvio;
    // 10 mm para a direita: esquerda lê 33, direita 34.
    TEST_ASSERT_TRUE(centralizacao_desvio(33, 34, CAL, desvio));
    TEST_ASSERT_EQUAL_FLOAT(10.0f, desvio);
    TEST_ASSERT_EQUAL_FLOAT(5.0f, centralizacao_inclinacao(33, 34, CAL));
}

void test_robo_a_esquerda_inclina_para_a_direita() {
    TEST_ASSERT_EQUAL_FLOAT(-4.0f, centralizacao_inclinacao(15, 52, CAL));
}

void test_so_parede_esquerda_usa_o_centro_da_esquerda() {
    float desvio;
    TEST_ASSERT_TRUE(centralizacao_desvio(23, 65535, CAL, desvio));
    TEST_ASSERT_EQUAL_FLOAT(0.0f, desvio);
    TEST_ASSERT_TRUE(centralizacao_desvio(30, 65535, CAL, desvio));
    TEST_ASSERT_EQUAL_FLOAT(7.0f, desvio);
}

void test_so_parede_direita_usa_o_centro_da_direita() {
    float desvio;
    TEST_ASSERT_TRUE(centralizacao_desvio(250, 44, CAL, desvio));
    TEST_ASSERT_EQUAL_FLOAT(0.0f, desvio);
    TEST_ASSERT_TRUE(centralizacao_desvio(250, 50, CAL, desvio));
    TEST_ASSERT_EQUAL_FLOAT(-6.0f, desvio);
}

void test_sem_parede_nao_inclina() {
    float desvio = 99.0f;
    TEST_ASSERT_FALSE(centralizacao_desvio(65535, 300, CAL, desvio));
    TEST_ASSERT_EQUAL_FLOAT(0.0f, desvio);
    TEST_ASSERT_EQUAL_FLOAT(0.0f, centralizacao_inclinacao(65535, 300, CAL));
}

void test_inclinacao_limitada() {
    TEST_ASSERT_EQUAL_FLOAT(10.0f, centralizacao_inclinacao(90, 10, CAL));
    TEST_ASSERT_EQUAL_FLOAT(-10.0f, centralizacao_inclinacao(0, 95, CAL));
}


// Corrida de 23/11: encostado na parede da direita no fim, a esquerda leu 53 (centro 22,
// ~31 mm a mais) e a direita só 39 (centro 46: o sensor achata perto da parede). A
// média (18 mm) escondia o robô colado; vale o lado que mostra mais.
static const CalibracaoCentro ROBO = {22.0f, 46.0f, 100, 0.5f, 10.0f, 15.0f, 20.0f};

void test_colado_na_direita_vale_o_lado_que_mostra_mais() {
    float desvio;
    TEST_ASSERT_TRUE(centralizacao_desvio(53, 39, ROBO, desvio));
    TEST_ASSERT_EQUAL_FLOAT(31.0f, desvio);
}

void test_colado_inclina_mais_que_o_maximo_normal() {
    // 31 mm x 0,5 = 15,5 graus: acima dos 10 normais, dentro dos 20 de colado.
    TEST_ASSERT_EQUAL_FLOAT(15.5f, centralizacao_inclinacao(53, 39, ROBO));
    // Bem colado: limitado a 20.
    TEST_ASSERT_EQUAL_FLOAT(20.0f, centralizacao_inclinacao(70, 39, ROBO));
    // Colado na esquerda (esquerda 0, direita 75): inclina para a direita.
    TEST_ASSERT_EQUAL_FLOAT(-14.5f, centralizacao_inclinacao(0, 75, ROBO));
}

void test_perto_do_centro_continua_a_media_e_o_maximo_normal() {
    float desvio;
    // Ruído com sinais opostos perto do centro: média.
    TEST_ASSERT_TRUE(centralizacao_desvio(25, 48, ROBO, desvio));
    TEST_ASSERT_EQUAL_FLOAT(0.5f, desvio);  // (3 + (-2)) / 2
    // 12 mm fora (abaixo de 15): continua no máximo normal de 10.
    TEST_ASSERT_EQUAL_FLOAT(6.0f, centralizacao_inclinacao(34, 40, ROBO));
}

void test_sem_campos_de_colado_funciona_como_antes() {
    // CAL não tem desvio_colado: o máximo continua 10 mesmo muito fora.
    TEST_ASSERT_EQUAL_FLOAT(10.0f, centralizacao_inclinacao(60, 30, CAL));
}


// Corrida seguinte, colado na direita em (3,1): esquerda 49 (27 acima do centro) e direita
// 50 (4 acima: parecia longe da parede). Antes dava a média, 11,5 mm (~6 graus).
void test_lado_cego_perto_da_parede_vale_o_outro() {
    float desvio;
    TEST_ASSERT_TRUE(centralizacao_desvio(49, 50, ROBO, desvio));
    TEST_ASSERT_EQUAL_FLOAT(27.0f, desvio);
    TEST_ASSERT_EQUAL_FLOAT(13.5f, centralizacao_inclinacao(49, 50, ROBO));
    // Os mesmos números das três últimas células: sempre para a esquerda, com força.
    TEST_ASSERT_TRUE(centralizacao_inclinacao(52, 42, ROBO) >= 15.0f);
    TEST_ASSERT_TRUE(centralizacao_inclinacao(60, 41, ROBO) >= 15.0f);
}

void test_discordancia_grande_dos_dois_lados_continua_media() {
    float desvio;
    // Um lado 20 para a direita e o outro 12 para a esquerda (acima do limite de cego):
    // não dá para confiar em nenhum dos dois, fica a média.
    TEST_ASSERT_TRUE(centralizacao_desvio(42, 58, ROBO, desvio));
    TEST_ASSERT_EQUAL_FLOAT(4.0f, desvio);
}

// Diagnóstico de 01/12: com aberturas no corredor, a esquerda lia até 98 mm abaixo do
// limiar de 100. Com desvio_max_mm, essa leitura não conta como parede na centralização.
void test_abertura_lida_abaixo_do_limiar_nao_centraliza() {
    CalibracaoCentro c = ROBO;
    c.desvio_max_mm = 35.0f;
    float d = 0.0f;
    // Esquerda 98 (76 do centro): ignorada; a direita no centro manda (desvio ~0).
    TEST_ASSERT_TRUE(centralizacao_desvio(98, 46, c, d));
    TEST_ASSERT_FLOAT_WITHIN(0.5f, 0.0f, d);
    // Sem o limite, a mesma leitura dava o robô muito à direita.
    TEST_ASSERT_TRUE(centralizacao_desvio(98, 46, ROBO, d));
    TEST_ASSERT_TRUE(d > 30.0f);
    // Parede de verdade longe (colado na direita: esquerda 49, 27 do centro) ainda conta.
    TEST_ASSERT_TRUE(centralizacao_desvio(49, 50, c, d));
    TEST_ASSERT_TRUE(d > 20.0f);
    // Só aberturas dos dois lados: sem parede para centralizar.
    TEST_ASSERT_FALSE(centralizacao_desvio(95, 95, c, d));
    // Direita a 90 (44 do centro): ignorada; vale a esquerda colada (2 mm).
    TEST_ASSERT_TRUE(centralizacao_desvio(2, 90, c, d));
    TEST_ASSERT_FLOAT_WITHIN(0.5f, -20.0f, d);
}

void test_realinha_so_fora_da_parede() {
    // Perto do centro: pode.
    TEST_ASSERT_TRUE(centralizacao_pode_realinhar(22, 46, ROBO, 20.0f));
    TEST_ASSERT_TRUE(centralizacao_pode_realinhar(32, 36, ROBO, 20.0f));
    // 16 mm fora (curva torta comum): ainda realinha.
    TEST_ASSERT_TRUE(centralizacao_pode_realinhar(38, 30, ROBO, 20.0f));
    // Colado na esquerda (leitura 0, 22 mm do centro): não.
    TEST_ASSERT_FALSE(centralizacao_pode_realinhar(0, 68, ROBO, 20.0f));
    // Colado na direita com o sensor da direita "cego" (esquerda 49, direita 50): não.
    TEST_ASSERT_FALSE(centralizacao_pode_realinhar(49, 50, ROBO, 20.0f));
    // Sem parede: não.
    TEST_ASSERT_FALSE(centralizacao_pode_realinhar(300, 300, ROBO, 20.0f));
}

int main() {
    UNITY_BEGIN();
    RUN_TEST(test_lado_cego_perto_da_parede_vale_o_outro);
    RUN_TEST(test_discordancia_grande_dos_dois_lados_continua_media);
    RUN_TEST(test_colado_na_direita_vale_o_lado_que_mostra_mais);
    RUN_TEST(test_colado_inclina_mais_que_o_maximo_normal);
    RUN_TEST(test_perto_do_centro_continua_a_media_e_o_maximo_normal);
    RUN_TEST(test_sem_campos_de_colado_funciona_como_antes);
    RUN_TEST(test_no_centro_nao_inclina_com_duas_paredes);
    RUN_TEST(test_leituras_diferentes_no_centro_nao_sao_erro);
    RUN_TEST(test_robo_a_direita_inclina_para_a_esquerda);
    RUN_TEST(test_robo_a_esquerda_inclina_para_a_direita);
    RUN_TEST(test_so_parede_esquerda_usa_o_centro_da_esquerda);
    RUN_TEST(test_so_parede_direita_usa_o_centro_da_direita);
    RUN_TEST(test_sem_parede_nao_inclina);
    RUN_TEST(test_inclinacao_limitada);
    RUN_TEST(test_abertura_lida_abaixo_do_limiar_nao_centraliza);
    RUN_TEST(test_realinha_so_fora_da_parede);
    return UNITY_END();
}
