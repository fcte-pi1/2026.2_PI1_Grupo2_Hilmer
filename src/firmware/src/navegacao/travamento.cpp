#include "travamento.h"

void DetectorTravamento::reiniciar(uint32_t agora_ms, int32_t contagem) {
    impulso_dado_ = false;
    inicio_ms_ = agora_ms;
    referencia_ms_ = agora_ms;
    referencia_contagem_ = contagem;
}

bool DetectorTravamento::atualizar(uint32_t agora_ms, int32_t contagem) {
    if (agora_ms - inicio_ms_ < carencia_ms_) {
        referencia_ms_ = agora_ms;
        referencia_contagem_ = contagem;
        return false;
    }
    if (contagem - referencia_contagem_ >= progresso_minimo_) {
        // Andou o suficiente: a janela recomeça daqui.
        referencia_ms_ = agora_ms;
        referencia_contagem_ = contagem;
        return false;
    }
    if (agora_ms - referencia_ms_ >= janela_ms_) {
        referencia_ms_ = agora_ms;
        referencia_contagem_ = contagem;
        return true;
    }
    return false;
}

DetectorTravamento::Acao DetectorTravamento::decidir(uint32_t agora_ms, int32_t contagem) {
    if (impulso_dado_ && contagem - contagem_impulso_ >= progresso_minimo_) {
        impulso_dado_ = false;  // o impulso resolveu: voltou a andar
    }
    if (!atualizar(agora_ms, contagem)) {
        return SEGUE;
    }
    if (!impulso_dado_) {
        impulso_dado_ = true;
        contagem_impulso_ = contagem;
        return IMPULSO;
    }
    impulso_dado_ = false;
    return RE;
}

float reforco_reta(float reforco, float contagens_por_s, float alvo, float ganho_por_s,
                   float maximo, float dt_s) {
    if (alvo > 0.0f) {
        float erro = 1.0f - contagens_por_s / alvo;
        if (erro > 1.0f) erro = 1.0f;
        if (erro < -1.0f) erro = -1.0f;
        reforco += ganho_por_s * erro * dt_s;
    }
    if (reforco < 0.0f) reforco = 0.0f;
    if (reforco > maximo) reforco = maximo;
    return reforco;
}

float sentido_re_lados_abertos(float erro_rumo, float zona_graus) {
    if (erro_rumo > zona_graus) return 1.0f;
    if (erro_rumo < -zona_graus) return -1.0f;
    return 0.0f;
}
