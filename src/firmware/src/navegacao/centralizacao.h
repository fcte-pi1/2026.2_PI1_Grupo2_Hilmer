// Centralização do robô no corredor pelas paredes laterais.
// Lógica pura: não inclui Arduino.h nem ESP-IDF, então roda nos testes do PC.
//
// Com o robô no centro do corredor, cada sensor lateral lê um valor próprio (posição no
// chassi e offset de cada VL53L0X): ESQUERDA e DIREITA não leem igual. O desvio do
// centro é medido em relação a esses valores, e não comparando um lado com o outro.
#pragma once

#include <cstdint>

struct CalibracaoCentro {
    float centro_esquerda_mm;  // leitura da esquerda com o robô no centro
    float centro_direita_mm;   // leitura da direita com o robô no centro
    uint16_t limiar_parede_mm; // acima disso (ou sem leitura) o lado não tem parede
    float ganho_graus_por_mm;  // inclinação do rumo por mm fora do centro
    float inclinacao_max_graus;
    // Robô colado numa parede: a partir deste desvio, a inclinação pode ir até
    // inclinacao_colado_graus (a normal não vence o atrito com o robô raspando). 0 desliga.
    float desvio_colado_mm = 0.0f;
    float inclinacao_colado_graus = 0.0f;
    // Com um lado a desvio_colado_mm ou mais e o outro a no máximo isto do próprio centro,
    // o outro é tratado como cego (sensor perto demais da parede) e vale o primeiro.
    float desvio_cego_mm = 8.0f;
    // Leitura lateral mais longe que isto do centro não é parede de verdade (o robô tem
    // ~27,7 mm de folga de cada lado): é o sensor vendo a quina ou uma abertura na
    // diagonal. Esse lado não entra na centralização (a detecção de paredes do mapa usa
    // limiar_parede_mm). 0 desliga.
    float desvio_max_mm = 0.0f;
};

// Quanto o robô está para a direita do centro, em mm (negativo: para a esquerda).
// Com as duas paredes apontando para lados diferentes (ruído perto do centro), a média
// das duas; apontando para o mesmo lado, ou com um lado claramente fora do centro e o
// outro quase no centro (sensor cego de perto), a maior delas: o sensor da direita "achata"
// perto da parede (encostado, lia ~40 mm, quase o centro de 46) e a média escondia que
// o robô estava colado. Com uma parede, só ela. Retorna false sem parede nenhuma (o
// desvio fica em 0).
bool centralizacao_desvio(uint16_t esquerda, uint16_t direita, const CalibracaoCentro &c,
                          float &desvio_mm);

// Inclinação do rumo, em graus, para levar o robô ao centro. Positivo: o robô está à
// direita do centro e o rumo inclina para a esquerda.
float centralizacao_inclinacao(uint16_t esquerda, uint16_t direita, const CalibracaoCentro &c);

// Realinhamento do rumo pelas paredes. Se a centralização fica pedindo inclinação para o
// mesmo lado, o rumo do giroscópio é que está torto em relação ao corredor (curva que saiu
// alguns graus diferente): uma parte da inclinação passa para o rumo, "ganho_por_s" por
// segundo. Inclinações pequenas para um lado e para o outro (perto do centro) se cancelam.
// "ajuste_acumulado" soma o que já foi passado nesta reta e fica limitado a
// +-ajuste_max_graus. Retorna o novo rumo.
// Se a inclinação de agora serve de evidência de rumo torto para o realinhamento. Não
// serve encostado numa parede (desvio de "colado_mm" ou mais): aí a inclinação vem do
// deslocamento lateral e do atrito com a parede, não do giroscópio. Diagnóstico de 01/12:
// colado na esquerda (leitura 0, 22 mm do centro), o realinhamento girou o rumo -13 graus
// e a curva seguinte, que parte desse rumo, saiu torta. Sem parede também não serve.
// "colado_mm" precisa ficar acima do desvio de uma curva torta comum (simulado: com a
// curva 12 graus torta o robô passa de 16 mm antes de o realinhamento trazê-lo de volta).
bool centralizacao_pode_realinhar(uint16_t esquerda, uint16_t direita,
                                  const CalibracaoCentro &c, float colado_mm);

float centralizacao_realinhar(float rumo, float inclinacao_graus, float dt_s, float ganho_por_s,
                              float &ajuste_acumulado, float ajuste_max_graus);
