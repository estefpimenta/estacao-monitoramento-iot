# Hardware e conexões

## Componentes da simulação

- ESP32 DevKit C V4: processamento, leitura das entradas e conectividade Wi-Fi.
- DHT22: sensor digital de temperatura e umidade.
- MQ2: módulo de sensor de gás com saída analógica utilizada pelo firmware.
- LED vermelho: atuador de sinalização visual.

## Mapeamento dos pinos

| Componente | Pino do componente | Pino ESP32 |
|---|---|---|
| DHT22 | VCC | 3V3 |
| DHT22 | DATA/SDA | GPIO 4 |
| DHT22 | GND | GND |
| MQ2 | VCC | 3V3 |
| MQ2 | AOUT | GPIO 33 |
| MQ2 | GND | GND |
| LED | Ânodo (A) | GPIO 26 |
| LED | Cátodo (C) | GND |

O pino digital `DOUT` do módulo MQ2 não é utilizado no circuito descrito.

## Funcionamento dos componentes

O DHT22 fornece as leituras de temperatura e umidade consultadas pelo firmware. O MQ2 fornece uma leitura analógica obtida por `analogRead()` no GPIO 33. O programa compara esse valor com o limite experimental `GAS_THRESHOLD`, definido como 3000. Quando o valor supera o limite, o ESP32 coloca o GPIO 26 em nível alto e acende o LED; nos demais casos, coloca o pino em nível baixo.

## Observação sobre a versão física

Este documento descreve as ligações do **diagrama Wokwi exportado**, no qual o MQ2 está alimentado em 3V3. A simulação não valida a compatibilidade elétrica de uma montagem física. Antes de reproduzir em hardware real, consulte a documentação do módulo MQ2 específico e verifique a tensão máxima da saída analógica em relação ao limite de entrada do ESP32. Se necessário, implemente um divisor de tensão ou interface de condicionamento. Utilize também resistor limitador de corrente em série com o LED físico.
