# Arquitetura do sistema

## Visão geral

O ESP32 concentra a aquisição dos dados, a lógica de acionamento do LED e a publicação das mensagens. O DHT22 é consultado por interface digital; o MQ2 é lido por entrada analógica. O ESP32 utiliza Wi-Fi para alcançar o broker MQTT pela rede IP.

```text
[DHT22: temperatura/umidade] --digital--> 
                                         \
                                          [ESP32] --Wi-Fi/TCP/IP--> [Broker MQTT HiveMQ]
                                         /                              |
[MQ2: leitura analógica] -------GPIO33--                               [Tópico MQTT]
                                          \
                                           --GPIO26--> [LED]
```

## Responsabilidades

- **Aquisição:** obter temperatura e umidade do DHT22 e leitura analógica do MQ2.
- **Processamento:** verificar se a leitura MQ2 ultrapassa o limite experimental 3000.
- **Atuação:** acender ou apagar o LED conforme o estado calculado.
- **Comunicação:** serializar os valores em JSON e publicar no tópico MQTT configurado.

O sistema opera em ciclos: verifica a conexão MQTT, processa as leituras, atualiza o LED, publica os dados e aguarda aproximadamente cinco segundos.
