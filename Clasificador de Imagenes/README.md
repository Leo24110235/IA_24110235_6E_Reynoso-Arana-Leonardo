# Clasificador de Imágenes con Transfer Learning (MobileNetV2)

Proyecto del 3er parcial: red neuronal entrenada en Google Colab para reconocer 3 clases de objetos utilizando fotografías propias.

## Clases y Dataset
* **Clases elegidas:** `axlrose`, `labubu` y `rigby`.
* **Cantidad de fotos:** 90 fotografías propias en total (30 fotos por clase), más 5 fotografías nuevas para prueba.

## Resultados del Entrenamiento
* **Exactitud final en entrenamiento:** 100%
* **Exactitud final en validación:** 100%

### Matriz de Confusión
![Matriz de Confusión](matriz.png)

### Gráfica de Exactitud
![Gráfica de Exactitud](grafica.png)

## Análisis de Pruebas con 5 Fotos Nuevas
* **Aciertos:** El modelo reconoció correctamente a **axlrose** (91% de confianza) y a **rigby** (98% de confianza).
* **Errores:** Confundió la foto nueva de **labubu** con **rigby** (70%) debido a que la figura estaba acostada sobre la misma mesa y fondo donde se tomaron varias fotos de Rigby. Asimismo, clasificó a la fuerza dos objetos desconocidos (un perro como *labubu* al 56% y un Mario de bloques como *axlrose* al 65%) porque la red neuronal solo conoce esas 3 categorías.
