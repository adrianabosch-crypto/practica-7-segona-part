#include <Arduino.h>
#include "Audio.h"
#include "SD.h"
#include "FS.h"
#include "SPI.h"

// Definición de pines para ESP32-S3
#define SD_CS    5
#define SPI_MOSI 21
#define SPI_MISO 20
#define SPI_SCK  18   

#define I2S_BCLK 16
#define I2S_LRC  17
#define I2S_DOUT 2

Audio audio;

void setup() {
  Serial.begin(115200);
  
  // Tiempo para abrir el monitor serie
  delay(2000); 
  Serial.println("\n--- Iniciando Reproductor Audio ---");

  // Configurar bus SPI manualmente para el S3
  SPI.begin(SPI_SCK, SPI_MISO, SPI_MOSI);

  // Inicializar SD con el bus SPI configurado
  if (!SD.begin(SD_CS)) {
    Serial.println("Error: No se pudo montar la tarjeta SD");
    // Si falla aquí, revisa el formato (FAT32) y los cables
    return;
  }
  Serial.println("Tarjeta SD montada con éxito");

  // Configurar pines I2S para el MAX98357A
  audio.setPinout(I2S_BCLK, I2S_LRC, I2S_DOUT);

  // Volumen (0 a 21)
  audio.setVolume(12);

  // Intentar conectar al archivo
  // Asegúrate de que el archivo se llame exactamente audio.wav en la SD
  audio.connecttoFS(SD, "/audio.wav");
}

void loop() {
  // Función crítica: debe ejecutarse lo más rápido posible
  audio.loop();
}

// --- Funciones de diagnóstico (Salen por el Monitor Serie) ---

void audio_info(const char *info) {
  Serial.print("audio_info: ");
  Serial.println(info);
}

void audio_error(const char *info) {
  Serial.print("ERROR AUDIO: ");
  Serial.println(info);
}

void audio_eof_mp3(const char *info) {
  Serial.println("Fin del archivo de audio.");
}