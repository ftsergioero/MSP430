# 💧 Detección de rupturas en redes de agua con Machine Learning en MSP430

![MSP430](https://img.shields.io/badge/MSP430FR5994-CC0000?logo=texasinstruments&logoColor=white)
![C](https://img.shields.io/badge/C-A8B9CC?logo=c&logoColor=black)
![Edge AI](https://img.shields.io/badge/Edge_AI-TinyML-6A1B9A)
![Estado](https://img.shields.io/badge/estado-investigaci%C3%B3n-blue)

Sistema embebido de **ultra bajo consumo** que detecta en **tiempo real** rupturas súbitas en tuberías de distribución de agua, ejecutando procesamiento de señales y modelos de **machine learning directamente en el microcontrolador** (Edge AI), sin depender de la nube.

> Proyecto de tesis de **Ingeniería en Telecomunicaciones y Electrónica** (CUJAE, 2026), desarrollado en el Grupo de Investigación de Instrumentación Electrónica y Sensores Inteligentes.
>
> **Tesis:** *Diseño de un algoritmo de aprendizaje automático orientado a dispositivos de borde para la detección de rupturas súbitas en sistemas de distribución de agua.*

---

## 🎯 Problema

Las rupturas en redes de agua provocan grandes pérdidas y suelen detectarse tarde. Los nodos de monitoreo instalados en campo funcionan con **baterías**, por lo que no pueden enviar continuamente los datos a un servidor: la detección debe hacerse **en el propio dispositivo** y con muy poco consumo.

## ⚙️ Solución

```
Sensor de presión ──► Procesamiento wavelet ──► Extracción de ──► Modelo de ML ──► ¿Ruptura?
                      (TWD + CCW)               características    en el MSP430
```

1. **Adquisición** de la señal de presión de la tubería.
2. **Procesamiento digital en tiempo real** con la *Transformada Wavelet Discreta (TWD)* y el *Criterio de Correlación Wavelet (CCW)* para aislar los eventos transitorios de presión.
3. **Extracción de características** de cada evento.
4. **Clasificación** con modelos de machine learning ejecutados en el microcontrolador.

### Modelos evaluados

- Regresión Logística
- Árboles de Decisión
- Redes Neuronales
- Máquinas de Vectores de Soporte (SVM)

## 🔋 Optimización para el borde

- Algoritmos adaptados a **aritmética de punto fijo (Q15)**.
- Uso del acelerador de bajo consumo **LEA** (*Low Energy Accelerator*) del MSP430FR5994 para reducir el uso de CPU y memoria.
- Diseño orientado a **funcionamiento autónomo con baterías de larga duración**.
- Validación experimental orientada a **alta precisión y baja tasa de falsos positivos**.

## 🧰 Tecnologías

| Área | Herramientas |
|---|---|
| Hardware | MSP430FR5994 (Texas Instruments), acelerador LEA |
| Firmware | C, Code Composer Studio |
| Procesamiento de señales | Transformada Wavelet Discreta, Criterio de Correlación Wavelet |
| Machine Learning | Regresión Logística, Árboles de Decisión, Redes Neuronales, SVM |

## 📄 Publicación

**Wavelet-Based Machine Learning for Real-Time Burst Detection on Embedded Edge Devices**
J. E. Chiang Crúz, A. Macia-Fiteni, **S. E. Rodríguez Pérez**, I. Lorenzo-Fonseca, J. Ramírez-Beltrán.
*International Conference on Computer Sciences (IHCONCS 2026)*, Zagreb, Croacia. Presentado el 17 de septiembre de 2026 · En prensa (NEU Press).

## 🏆 Trabajo relacionado

Antes de la tesis desarrollé, en el mismo grupo, la **sincronización por GPS de nodos registradores de bajo consumo** con MSP430FR5994 para localizar eventos en redes de agua. Ese trabajo recibió dos **Premios Relevantes**:

- XXVII Fórum Nacional de Estudiantes Universitarios de Ciencias Técnicas (2026).
- Jornada Científica de la Facultad de Telecomunicaciones y Electrónica, CUJAE (2026).

## 👤 Autor

**Sergio Rodríguez Pérez** — Ingeniero en Telecomunicaciones y Electrónica

[![LinkedIn](https://img.shields.io/badge/LinkedIn-0A66C2?logo=linkedin&logoColor=white)](https://www.linkedin.com/in/sergio-enrique-rodr%C3%ADguez-p%C3%A9rez-b0389544b/)
[![GitHub](https://img.shields.io/badge/GitHub-ftsergioero-181717?logo=github&logoColor=white)](https://github.com/ftsergioero)
