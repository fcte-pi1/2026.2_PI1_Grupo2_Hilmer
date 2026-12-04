// Giroscópio da IMU MPU6050 (U5, módulo GY-521) por I2C (doc 4.3, seção 4.3).
// O acelerômetro do MPU6050 não é usado.
#pragma once

#include <Wire.h>

#include <cstdint>

// Pino AD0 no GND (o módulo GY-521 já tem o resistor para o GND).
constexpr uint8_t IMU_ENDERECO_PADRAO = 0x68;

// O barramento I2C já deve estar iniciado. Reinicia e configura o giroscópio.
// Retorna false se o MPU6050 não responder ou o WHO_AM_I não conferir.
bool imu_iniciar(TwoWire &wire, uint8_t endereco = IMU_ENDERECO_PADRAO);

// Mede o offset do eixo Z com o robô parado (leva cerca de 1 s).
// Retorna false se o robô se mexeu durante a medição; nesse caso o offset anterior é mantido.
// "variacao_max": maior diferença aceita entre as leituras (graus/s); o padrão é 2.
bool imu_calibrar(float variacao_max = 2.0f);

// Da última calibração: diferença entre a maior e a menor leitura (graus/s) e quantas
// leituras deram certo (de 200). Para mostrar por que ela falhou.
float imu_ultima_variacao();
int imu_ultimas_validas();

// Configura o MPU6050 de novo (depois de o barramento I2C travar ou o módulo perder a
// alimentação, ele volta em modo sleep) mantendo o offset já calibrado.
bool imu_reiniciar();

// Velocidade angular no eixo Z, em graus/s, já sem o offset.
// Positivo é giro anti-horário visto de cima (para a esquerda), com o módulo
// montado com o componente para cima. Retorna false se a leitura falhar.
bool imu_ler_giro_z(float &graus_por_segundo);
