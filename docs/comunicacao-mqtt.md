# Comunicação MQTT

## Parâmetros configurados no firmware

| Parâmetro | Configuração |
|---|---|
| Broker | `broker.hivemq.com` |
| Porta | `1883` |
| Transporte | TCP sobre IP |
| Cliente | ESP32 usando `WiFiClient` e `PubSubClient` |
| Tópico | `estefanno/estacao/monitoramento` |
| Direção | Publicação de mensagens pelo ESP32 (publisher) |
| Payload | JSON |

## Sequência de comunicação

1. O ESP32 associa-se à rede Wi-Fi `Wokwi-GUEST`.
2. A biblioteca `PubSubClient` configura o endereço e a porta do broker.
3. O ESP32 estabelece uma conexão MQTT com um identificador de cliente gerado pelo firmware.
4. Após ler os sensores e calcular o estado, o programa monta uma mensagem JSON.
5. A função `publish()` envia o payload ao tópico definido.
6. Clientes inscritos no mesmo tópico podem receber as mensagens publicadas.

## Estrutura do payload

```json
{
  "temperatura": 24.00,
  "umidade": 40.00,
  "mq2": 3628,
  "status": "alerta"
}
```

Este é um exemplo ilustrativo, não uma medição fixa. Os campos `temperatura` e `umidade` são leituras do DHT22; `mq2` é a leitura analógica bruta; `status` é `alerta` quando `mq2` é maior que 3000 e `normal` caso contrário.

## Broker público e segurança

O broker público HiveMQ é utilizado para fins didáticos e testes. O firmware está configurado para TCP na porta 1883, sem TLS ou credenciais. As mensagens e o nome do tópico podem ser observados por outros usuários do broker público. Para implantação real, seria necessário utilizar broker controlado, autenticação, transporte protegido por TLS, política de tópicos e tratamento de reconexão apropriado.
