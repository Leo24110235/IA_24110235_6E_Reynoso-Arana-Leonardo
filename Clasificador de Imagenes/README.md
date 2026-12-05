Ahora Colab forma parte de los planes de IA de Google. Disfruta de mayor capacidad de computación y de un paquete con nuevas herramientas de IA en un solo pack.
Clasificador_Reynoso_Arana_Leonardo_24110235.ipynb
Clasificador_Reynoso_Arana_Leonardo_24110235.ipynb_
Haz doble clic (o pulsa Intro) para editar

Explicación y Resultados del Modelo
Clases elegidas: axlrose, labubu y rigby.
Cantidad de fotos: 90 fotos en total (30 fotos por cada clase en distintos ángulos y luces), más 5 fotos nuevas para la prueba final.
Exactitud obtenida: El modelo logró un 70% de exactitud tanto en entrenamiento como en validación al terminar las 8 épocas.
¿En qué se equivoca el modelo y por qué? Al probar el modelo con 5 fotos nuevas (3 de mis figuras y 2 de objetos distintos que no conocía), pasó lo siguiente:

Aciertos: Reconoció correctamente a axlrose (91% de seguridad) y a rigby (98% de seguridad).
Error entre clases conocidas: Confundió la foto nueva de labubu con rigby (70%), porque la figura estaba acostada de lado sobre la misma mesa y fondo donde se tomaron varias fotos de Rigby.
Objetos desconocidos: Al mostrarle un perro y una figura de Mario Bros (que no pertenecen a ninguna carpeta), el modelo los clasificó a la fuerza como labubu (56%, por las orejas largas) y axlrose (65%, por los colores rojo y azul), ya que la red neuronal solo conoce esas 3 categorías y siempre elige la más parecida.

[13]
1 min



[11]
21 s
import numpy as np, matplotlib.pyplot as plt
from sklearn.metrics import ConfusionMatrixDisplay

plt.plot(hist.history["accuracy"], label="entrenamiento")
plt.plot(hist.history["val_accuracy"], label="validación")
plt.legend()
plt.title("Exactitud")
plt.show()

y_real, y_pred = [], []
for x, y in val:
    y_real += list(y.numpy())
    y_pred += list(np.argmax(modelo.predict(x, verbose=0), axis=1))

ConfusionMatrixDisplay.from_predictions(y_real, y_pred, display_labels=clases)
plt.show()


[10]
1 min
hist = modelo.fit(train, validation_data=val, epochs=8)
Epoch 1/8
5/5 ━━━━━━━━━━━━━━━━━━━━ 59s 8s/step - accuracy: 0.2639 - loss: 1.4529 - val_accuracy: 0.1667 - val_loss: 1.3698
Epoch 2/8
5/5 ━━━━━━━━━━━━━━━━━━━━ 5s 1s/step - accuracy: 0.5694 - loss: 0.8459 - val_accuracy: 0.7778 - val_loss: 0.7222
Epoch 3/8
5/5 ━━━━━━━━━━━━━━━━━━━━ 7s 1s/step - accuracy: 0.9028 - loss: 0.4655 - val_accuracy: 0.9444 - val_loss: 0.4189
Epoch 4/8
5/5 ━━━━━━━━━━━━━━━━━━━━ 9s 1s/step - accuracy: 0.9861 - loss: 0.2877 - val_accuracy: 0.9444 - val_loss: 0.3392
Epoch 5/8
5/5 ━━━━━━━━━━━━━━━━━━━━ 6s 1s/step - accuracy: 1.0000 - loss: 0.1827 - val_accuracy: 0.9444 - val_loss: 0.2866
Epoch 6/8
5/5 ━━━━━━━━━━━━━━━━━━━━ 5s 1s/step - accuracy: 1.0000 - loss: 0.1340 - val_accuracy: 0.9444 - val_loss: 0.2146
Epoch 7/8
5/5 ━━━━━━━━━━━━━━━━━━━━ 7s 2s/step - accuracy: 1.0000 - loss: 0.0929 - val_accuracy: 1.0000 - val_loss: 0.1246
Epoch 8/8
5/5 ━━━━━━━━━━━━━━━━━━━━ 8s 989ms/step - accuracy: 1.0000 - loss: 0.0694 - val_accuracy: 1.0000 - val_loss: 0.0923

[9]
1 s
base = tf.keras.applications.MobileNetV2(input_shape=(224,224,3), include_top=False, weights="imagenet")
base.trainable = False

modelo = tf.keras.Sequential([
    tf.keras.layers.Rescaling(1/127.5, offset=-1),
    base,
    tf.keras.layers.GlobalAveragePooling2D(),
    tf.keras.layers.Dense(len(clases), activation="softmax")
])

modelo.compile(optimizer="adam", loss="sparse_categorical_crossentropy", metrics=["accuracy"])

[7]
1 s
import tensorflow as tf

train = tf.keras.utils.image_dataset_from_directory("dataset", validation_split=0.2, subset="training", seed=1, image_size=(224,224), batch_size=16)
val = tf.keras.utils.image_dataset_from_directory("dataset", validation_split=0.2, subset="validation", seed=1, image_size=(224,224), batch_size=16)
clases = train.class_names
print(clases)
Found 90 files belonging to 3 classes.
Using 72 files for training.
Found 90 files belonging to 3 classes.
Using 18 files for validation.
['axlrose', 'labubu', 'rigby']

[5]
23 min
from google.colab import files
import os

# Subir el archivo zip
subido = files.upload()
nombre_zip = list(subido.keys())[0]

# Descomprimir y mostrar el contenido
!unzip -q "{nombre_zip}" -d .
print("Archivos y carpetas en el directorio actual:", os.listdir("."))

Productos de pago de Colab
-
Cancelar contratos
