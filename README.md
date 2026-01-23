Proyecto Coche Controlado por Smartphone con ESP32 y FreeRTOS

Este proyecto consiste en un coche robótico controlado mediante un smartphone, utilizando un ESP32 como controlador principal. Para gestionar las tareas de manera eficiente, se emplea FreeRTOS, permitiendo la programación concurrente y paralela.

El ESP32 ejecuta el código principal y gestiona tanto el control del vehículo como la lectura de sensores. Las tareas se distribuyen entre los dos núcleos del microcontrolador. En el Core 0 se encuentra controlTask, encargada del control general del coche y de la máquina de estados. En el Core 1 se ejecutan remoteTask (gestión de comunicación remota mediante MQTT), lcdTask (control de la pantalla LCD) y sensorTask (lectura de sensores, incluyendo giroscopio y línea).

La comunicación entre el smartphone y el coche se realiza mediante MQTT, usando un esquema de publicador/suscriptor. El smartphone actúa como publicador, enviando datos de control y movimiento, mientras que el ESP32 funciona como suscriptor, recibiendo los mensajes y ejecutando las acciones correspondientes. Para ello, se utiliza un PC como broker MQTT, implementado con Mosquitto, que gestiona toda la comunicación.

Se utilizan los siguientes topics en MQTT:

esp32/fmsCoche: Envía strings que indican y modifican los estados de la máquina de estados del coche.

esp32/gyroX: Envía el valor de roll detectado por el giroscopio del smartphone.

esp32/gyroY: Envía el valor de pitch detectado por el giroscopio del smartphone.

El coche funciona mediante una máquina de estados finita (FSM) con tres modos de operación: modo línea, modo gyro y modo manual. La transición entre los estados se controla mediante flags encapsulados, que determinan cuándo cambiar de un modo a otro.

En el modo línea, el coche sigue una trayectoria definida utilizando 8 sensores infrarrojos dispuestos en línea. Los sensores en los extremos tienen mayor peso al decidir la corrección de dirección. Para garantizar estabilidad y precisión en el seguimiento de la línea, se implementa un controlador PID.

En el modo gyro, el coche responde a la inclinación del smartphone, usando los valores de roll y pitch enviados a través de MQTT. En el modo manual, el coche actúa directamente según los comandos enviados desde la aplicación del smartphone.

La pantalla LCD permite mostrar información relevante del coche en tiempo real, incluyendo cuando el dispositivo se conecta, cuando el broker MQTT se conecta, y el estado actual de la máquina de estados.

Gracias a FreeRTOS, las tareas críticas se ejecutan de manera concurrente, distribuyendo las funciones entre los núcleos del ESP32 y garantizando una respuesta rápida y eficiente a los comandos del usuario y a los cambios del entorno.
