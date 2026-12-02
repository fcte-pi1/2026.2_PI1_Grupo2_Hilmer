#include "centralizacao.h"

bool centralizacao_desvio(uint16_t esquerda, uint16_t direita, const CalibracaoCentro &c,
                          float &desvio_mm) {
    bool parede_esquerda = esquerda <= c.limiar_parede_mm;
    bool parede_direita = direita <= c.limiar_parede_mm;
    // Robô para a direita: a esquerda lê mais que no centro e a direita, menos.
    float desvio_esquerda = (float)esquerda - c.centro_esquerda_mm;
    float desvio_direita = c.centro_direita_mm - (float)direita;
    // Diagnóstico de 01/12: na mesma reta a esquerda ia de 2 a 98 mm (aberturas e quinas
    // lidas abaixo do limiar de 100). A 98 a centralização "via" o robô 76 mm à direita,
    // inclinava 20 graus para a esquerda e jogava o robô contra a parede.
    if (c.desvio_max_mm > 0.0f) {
        if (desvio_esquerda > c.desvio_max_mm || desvio_esquerda < -c.desvio_max_mm) {
            parede_esquerda = false;
        }
        if (desvio_direita > c.desvio_max_mm || desvio_direita < -c.desvio_max_mm) {
            parede_direita = false;
        }
    }
    if (parede_esquerda && parede_direita) {
        float modulo_esquerda = desvio_esquerda < 0 ? -desvio_esquerda : desvio_esquerda;
        float modulo_direita = desvio_direita < 0 ? -desvio_direita : desvio_direita;
        bool esquerda_maior = modulo_esquerda >= modulo_direita;
        float maior = esquerda_maior ? modulo_esquerda : modulo_direita;
        float menor = esquerda_maior ? modulo_direita : modulo_esquerda;
        bool mesmo_lado = desvio_esquerda * desvio_direita > 0.0f;
        // Um lado claramente fora do centro e o outro "no centro": encostado, o sensor do
        // lado da parede fica perto demais (abaixo de ~30 mm o VL53L0X perde precisão) e
        // lê quase o valor de centro. Na corrida, colado na direita: esquerda 49 (centro
        // 22), direita 50 (centro 46). Vale o lado que mostra o desvio.
        bool um_lado_cego = c.desvio_colado_mm > 0.0f && maior >= c.desvio_colado_mm &&
                            menor <= c.desvio_cego_mm;
        if (mesmo_lado || um_lado_cego) {
            // Vale o que mostra mais (o outro pode estar achatado perto da parede).
            desvio_mm = esquerda_maior ? desvio_esquerda : desvio_direita;
        } else {
            desvio_mm = 0.5f * (desvio_esquerda + desvio_direita);
        }
    } else if (parede_esquerda) {
        desvio_mm = desvio_esquerda;
    } else if (parede_direita) {
        desvio_mm = desvio_direita;
    } else {
        desvio_mm = 0.0f;
        return false;
    }
    return true;
}

float centralizacao_inclinacao(uint16_t esquerda, uint16_t direita, const CalibracaoCentro &c) {
    float desvio;
    centralizacao_desvio(esquerda, direita, c, desvio);
    float inclinacao = c.ganho_graus_por_mm * desvio;
    float maximo = c.inclinacao_max_graus;
    float modulo = desvio < 0 ? -desvio : desvio;
    if (c.desvio_colado_mm > 0.0f && modulo >= c.desvio_colado_mm) {
        maximo = c.inclinacao_colado_graus;  // colado na parede: sai com mais força
    }
    if (inclinacao > maximo) {
        inclinacao = maximo;
    } else if (inclinacao < -maximo) {
        inclinacao = -maximo;
    }
    return inclinacao;
}

float centralizacao_realinhar(float rumo, float inclinacao_graus, float dt_s, float ganho_por_s,
                              float &ajuste_acumulado, float ajuste_max_graus) {
    float passo = ganho_por_s * inclinacao_graus * dt_s;
    float novo = ajuste_acumulado + passo;
    if (novo > ajuste_max_graus) {
        novo = ajuste_max_graus;
    } else if (novo < -ajuste_max_graus) {
        novo = -ajuste_max_graus;
    }
    float aplicado = novo - ajuste_acumulado;
    ajuste_acumulado = novo;
    return rumo + aplicado;
}

bool centralizacao_pode_realinhar(uint16_t esquerda, uint16_t direita,
                                  const CalibracaoCentro &c, float colado_mm) {
    float desvio;
    if (!centralizacao_desvio(esquerda, direita, c, desvio)) {
        return false;
    }
    float modulo = desvio < 0 ? -desvio : desvio;
    return colado_mm <= 0.0f || modulo < colado_mm;
}
