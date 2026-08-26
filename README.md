# Estação Meteorológica com Arduino

## Sobre o projeto

Estação meteorológica baseada em **Arduino**, desenvolvida para monitorar as condições do ambiente em tempo real. O projeto utiliza sensores para medir **temperatura, umidade e pressão atmosférica**, apresentando as informações em um display LCD 16×2 com interface organizada.

Além das medições atuais, o sistema registra valores **máximos e mínimos** e identifica a **tendência da pressão atmosférica**.

## Funcionalidades

* Medição de temperatura em °C
* Medição de umidade relativa em %
* Medição da pressão atmosférica em hPa
* Exibição em LCD 16×2 I2C
* Valores máximos e mínimos de temperatura
* Valores máximos e mínimos de umidade
* Identificação da tendência da pressão:

  * Subindo
  * Caindo
  * Estável
* Ícones personalizados no display
* Atualização automática das informações
* Monitoramento pelo Serial Monitor
* Detecção de falhas no BMP280 e DHT22
* Compatibilidade com diferentes endereços do BMP280

## Componentes

| Componente           |          Quantidade |
| -------------------- | ------------------: |
| Arduino Uno          |                   1 |
| Sensor DHT22         |                   1 |
| Sensor BMP280        |                   1 |
| Display LCD 16×2 I2C |                   1 |
| Jumpers              | Conforme necessário |
| Protoboard           |                   1 |

## Ligações

### DHT22

| DHT22 | Arduino Uno |
| ----- | ----------- |
| VCC   | 5V          |
| GND   | GND         |
| DATA  | D2          |

### BMP280

| BMP280 | Arduino Uno |
| ------ | ----------- |
| VCC    | 3.3V        |
| GND    | GND         |
| SDA    | A4          |
| SCL    | A5          |

### LCD I2C

| LCD | Arduino Uno |
| --- | ----------- |
| VCC | 5V          |
| GND | GND         |
| SDA | A4          |
| SCL | A5          |

> **Atenção:** confirme a tensão de alimentação do seu módulo BMP280. Alguns módulos possuem regulador e aceitam 5 V, enquanto outros devem ser alimentados somente com 3,3 V.

## Bibliotecas

Instale as seguintes bibliotecas pelo **Arduino IDE → Gerenciar Bibliotecas**:

* `DHT sensor library`
* `Adafruit BMP280 Library`
* `Adafruit Unified Sensor`
* `LiquidCrystal I2C`

## Interface

A tela principal apresenta:

```text
 T: 25.4 C  U:62%
 P:1013 hPa
```

O sistema também alterna entre telas para apresentar informações detalhadas:

```text
 TEMPERATURA
Atual:25.4 C
```

```text
MAX:28.7 C
MIN:21.2 C
```

```text
 UMIDADE
Atual:62 %
```

```text
MAX:78 %
MIN:48 %
```

E a pressão:

```text
 PRESSAO
1013 hPa ↑
```

## Instalação

1. Monte os componentes conforme o esquema de ligação.
2. Conecte o Arduino ao computador.
3. Abra o arquivo `.ino` no Arduino IDE.
4. Instale as bibliotecas necessárias.
5. Se necessário, altere o endereço I2C do LCD.
6. Selecione **Arduino Uno** em `Ferramentas → Placa`.
7. Selecione a porta COM correspondente.
8. Faça o upload do código.
9. Aguarde a inicialização da estação.

## Endereço do LCD

O código utiliza inicialmente:

```cpp
LiquidCrystal_I2C lcd(0x27, 16, 2);
```

Se o LCD acender, mas não apresentar informações, tente:

```cpp
LiquidCrystal_I2C lcd(0x3F, 16, 2);
```

## BMP280

O programa tenta automaticamente os dois endereços mais comuns:

```text
0x76
0x77
```

Isso facilita a utilização de diferentes módulos BMP280.

## Monitor Serial

Abra o **Monitor Serial** em `9600 baud` para acompanhar as medições:

```text
-----------------------
Temperatura: 25.40 C
Umidade: 62.00 %
Pressao: 1013.20 hPa
Temp MAX: 28.70 C
Temp MIN: 21.20 C
Tendencia: ESTAVEL
```

## Estrutura do projeto

```text
estacao-meteorologica/
│
├── estacao-meteorologica.ino
└── README.md
```

## Possíveis melhorias

O projeto pode ser expandido para uma estação meteorológica mais avançada, adicionando:

* RTC DS3231 para data e hora
* Cartão SD para armazenamento histórico
* Display LCD 20×4
* Display OLED
* Gráficos de temperatura e pressão
* Sensor BME280
* Previsão baseada na tendência barométrica
* Registro diário de máximas e mínimas
* Comunicação Wi-Fi
* Dashboard web
* MQTT
* Integração com Home Assistant
* Alimentação por bateria e painel solar

## Autor

**Fabricio Kanashii**

## Contato

**Instagram:** [@fabricio_kanashii](https://instagram.com/fabricio_kanashii)

**WhatsApp:** (85) 99295-4741
