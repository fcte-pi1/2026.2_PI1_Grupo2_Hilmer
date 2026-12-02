// Detecta o robô travado andando para a frente (encostado numa parede ou preso numa
// quina): os encoders quase não avançam enquanto os motores estão ligados.
// Lógica pura: não inclui Arduino.h nem ESP-IDF, então roda nos testes do PC.
#pragma once

#include <cstdint>

class DetectorTravamento {
public:
    // "janela_ms": tempo sem progresso para considerar travado. "progresso_minimo":
    // contagens que o robô precisa andar nessa janela. "carencia_ms": logo depois de sair
    // do repouso a roda ainda está acelerando, então não conta.
    DetectorTravamento(uint32_t janela_ms, int32_t progresso_minimo, uint32_t carencia_ms)
        : janela_ms_(janela_ms), progresso_minimo_(progresso_minimo), carencia_ms_(carencia_ms) {}

    // Começo do movimento (ou retomada depois da ré).
    void reiniciar(uint32_t agora_ms, int32_t contagem);

    // Chamar a cada ciclo com a contagem andada. Retorna true uma vez ao travar; depois
    // recomeça a contar a partir daí.
    bool atualizar(uint32_t agora_ms, int32_t contagem);

    // O que fazer ao parar de avançar. Na primeira vez sem progresso, IMPULSO: a roda pode
    // só ter perdido força (atrito, bateria mais baixa) e um impulso de arranque resolve,
    // sem ré. Se depois do impulso continuar sem andar PROGRESSO_MINIMO, RE: está preso
    // de verdade (parede, quina). Andando de novo, volta a começar pelo impulso.
    enum Acao { SEGUE, IMPULSO, RE };
    Acao decidir(uint32_t agora_ms, int32_t contagem);

private:
    uint32_t janela_ms_;
    int32_t progresso_minimo_;
    uint32_t carencia_ms_;
    uint32_t inicio_ms_ = 0;
    uint32_t referencia_ms_ = 0;
    int32_t referencia_contagem_ = 0;
    bool impulso_dado_ = false;
    int32_t contagem_impulso_ = 0;
};

// Reforço da velocidade na reta: com a bateria mais baixa ou mais atrito, o robô andava
// tão devagar que o detector de travamento achava que tinha batido e ficava em ré e
// retomada sem fim (diagnóstico de 01/12: 7 a 12 impulsos por célula com a frente livre).
// Andando abaixo de "alvo" contagens/s, o reforço sobe "ganho_por_s" por segundo (na
// proporção do que falta); acima, desce. Fica entre 0 e "maximo". Retorna o novo reforço.
float reforco_reta(float reforco, float contagens_por_s, float alvo, float ganho_por_s,
                   float maximo, float dt_s);

// Lado para onde a ré da reta gira o nariz (+1 esquerda, -1 direita, 0 reto) com os dois
// lados abertos, quando os sensores laterais não mostram onde está a quina. Vai para o
// lado do rumo pedido ("erro_rumo" = rumo pedido - ângulo, positivo: o robô está virado à
// direita do que devia, a quina está à direita, então o nariz vai para a esquerda). Com o
// erro menor que "zona_graus", ré reta.
float sentido_re_lados_abertos(float erro_rumo, float zona_graus);
