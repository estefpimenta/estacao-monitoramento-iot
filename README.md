# Estação Inteligente para Monitoramento de Condições Ambientais

Protótipo acadêmico de Internet das Coisas (IoT) desenvolvido com ESP32, sensores DHT22 e MQ2, um LED como atuador e comunicação MQTT. O projeto foi implementado e testado em ambiente de simulação Wokwi.

> **Escopo:** este é um protótipo didático para observar variáveis ambientais. As leituras do MQ2 são valores analógicos brutos e não representam concentração de gás em ppm nem uma medição certificada da qualidade do ar. O sistema não realiza diagnóstico ou avaliação clínica.

## Demonstração e projeto

- Simulação Wokwi: https://wokwi.com/projects/476340655672567809
- Repositório: https://github.com/estefpimenta/estacao-monitoramento-iot

## Funcionamento resumido

1. O ESP32 inicializa o sensor DHT22 e configura o LED.
2. O ESP32 conecta-se à rede Wi-Fi de simulação `Wokwi-GUEST`.
3. O cliente MQTT conecta-se ao broker público `broker.hivemq.com`, usando TCP na porta `1883`.
4. A cada ciclo, o ESP32 lê temperatura e umidade do DHT22 e o valor analógico do sensor MQ2.
5. Se a leitura analógica do MQ2 for superior ao limite experimental `3000`, o LED é acionado e o estado é definido como `alerta`. Caso contrário, o LED permanece apagado e o estado é `normal`.
6. Os dados são publicados em JSON no tópico MQTT `estefanno/estacao/monitoramento`.

O intervalo definido no código entre publicações é de aproximadamente 5 segundos, sem considerar o tempo adicional de execução e eventuais reconexões.

## Hardware e conexões

| Componente | Conexão ao ESP32 | Função |
|---|---|---|
| ESP32 DevKit | — | Unidade de processamento e conexão Wi-Fi |
| DHT22 | VCC → 3V3; DATA → GPIO 4; GND → GND | Leitura de temperatura e umidade |
| MQ2 (módulo simulado) | VCC → 3V3; AOUT → GPIO 33; GND → GND | Leitura analógica experimental |
| LED vermelho | Ânodo → GPIO 26; cátodo → GND | Sinalização visual do estado de alerta |

O diagrama correspondente está em [`hardware/diagram.json`](hardware/diagram.json). A descrição detalhada está em [`hardware/componentes.md`](hardware/componentes.md).

## Software

- Plataforma de prototipagem e editor de código: Wokwi.
- Microcontrolador simulado: ESP32 DevKit C V4.
- Linguagem: C++ (ambiente Arduino para ESP32).
- Bibliotecas: `WiFi.h` (ambiente ESP32), `DHT sensor library` e `PubSubClient`.
- Código principal: [`src/sketch.ino`](src/sketch.ino).

## Comunicação MQTT

- Broker público: `broker.hivemq.com`
- Transporte: TCP
- Porta configurada no firmware: `1883`
- Tópico de publicação: `estefanno/estacao/monitoramento`
- Formato do payload: JSON

Exemplo ilustrativo de payload:

```json
{
  "temperatura": 24.00,
  "umidade": 40.00,
  "mq2": 3628,
  "status": "alerta"
}
```

Os valores acima são apenas um exemplo de formato. `mq2` contém a leitura analógica bruta e `status` decorre da comparação com o limite experimental configurado no firmware.

Detalhes: [`docs/comunicacao-mqtt.md`](docs/comunicacao-mqtt.md).

## Como reproduzir a simulação

1. Abra o projeto no Wokwi pelo link acima.
2. Confira o diagrama e as conexões descritas neste repositório.
3. Execute a simulação.
4. Observe as leituras e mensagens no Monitor Serial.
5. Para verificar a publicação MQTT, conecte um cliente MQTT ao broker público `broker.hivemq.com` e assine o tópico `estefanno/estacao/monitoramento`.

O broker é público e compartilhado. O tópico pode ser observado por terceiros; não publique dados pessoais ou informações confidenciais. O serviço público é adequado a testes e aprendizagem, não a aplicações de produção.

## Documentação

- [Componentes e conexões](hardware/componentes.md)
- [Arquitetura do sistema](docs/arquitetura.md)
- [Comunicação MQTT](docs/comunicacao-mqtt.md)
- [Fluxograma de funcionamento](docs/fluxograma.md)

## Limitações conhecidas

- O limite MQ2 de `3000` é experimental e específico da simulação; não é um limite normativo ou uma concentração em ppm.
- A simulação no Wokwi não comprova segurança elétrica nem desempenho de sensores em hardware físico.
- Para montagem física, é necessário verificar as especificações elétricas do módulo MQ2 e a tolerância de entrada do ESP32. Não conecte uma saída analógica potencialmente superior a 3,3 V diretamente ao ESP32; utilize condicionamento/divisor de tensão apropriado quando necessário. O LED físico também deve ter resistor limitador de corrente.
- O broker MQTT utilizado é público e não oferece, nesta configuração, autenticação ou criptografia no transporte.

## Licença

Ainda não foi definida uma licença para este projeto.
