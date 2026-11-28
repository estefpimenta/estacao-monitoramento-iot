# Fluxograma de funcionamento

```mermaid
flowchart TD
    A([Início]) --> B[Inicializar Serial, DHT22 e LED]
    B --> C[Conectar ao Wi-Fi]
    C --> D[Configurar broker e conectar MQTT]
    D --> E{MQTT conectado?}
    E -- Não --> F[Tentar reconectar]
    F --> E
    E -- Sim --> G[Executar loop MQTT]
    G --> H[Ler temperatura e umidade do DHT22]
    H --> I[Ler entrada analógica do MQ2]
    I --> J{Leitura DHT válida?}
    J -- Não --> K[Registrar erro e aguardar]
    K --> E
    J -- Sim --> L{MQ2 maior que 3000?}
    L -- Sim --> M[Acender LED e definir alerta]
    L -- Não --> N[Apagar LED e definir normal]
    M --> O[Montar payload JSON]
    N --> O
    O --> P[Publicar no tópico MQTT]
    P --> Q[Aguardar 5 segundos]
    Q --> E
```
