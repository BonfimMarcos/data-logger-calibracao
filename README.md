# Registrador de Dados de Calibração (Data Logger)

Simulação em Arduino de um registrador de temperatura com **data e hora**, comparação com um **padrão de referência** e **relatório de calibração com incerteza de medição**.

Projeto desenvolvido a partir da minha experiência profissional com calibração, segurança elétrica e manutenção de equipamentos médicos, aplicada a um contexto de sistemas embarcados.

▶️ **Simulação online (Wokwi):** (https://wokwi.com/projects/482404721965715457)

![Simulação no Wokwi](docs/simulacao.png)

## Objetivo

Reproduzir, em escala didática, o fluxo básico de uma calibração de temperatura:

1. Registrar leituras do instrumento sob teste (IUT) com rastreabilidade de data e hora.
2. Comparar as leituras com o valor de um padrão de referência.
3. Calcular o erro de indicação e a correção.
4. Estimar a incerteza de medição e emitir o resultado no formato `erro ± U`.

## Componentes (simulados)

| Componente | Função |
|---|---|
| Arduino Uno | Processamento e saída serial |
| DS18B20 | Instrumento sob teste (sensor de temperatura digital, 1-Wire) |
| RTC DS1307 | Registro de data e hora (I²C) |
| Resistor 4,7 kΩ | Pull-up do barramento 1-Wire |

### Ligações

| Origem | Destino |
|---|---|
| DS18B20 VCC | 5V |
| DS18B20 GND | GND |
| DS18B20 DQ | Pino digital 2 (com pull-up de 4,7 kΩ para 5V) |
| RTC 5V | 5V |
| RTC GND | GND |
| RTC SDA | A4 |
| RTC SCL | A5 |

O arquivo `diagram.json` contém o circuito completo para importação no Wokwi.

## Metodologia

A cada ciclo, o programa lê a temperatura e grava uma linha CSV:

```
data;hora;referencia_C;medido_C;erro_C
```

A cada série de **N = 10 leituras**, é impresso um relatório com:

- **Média** das leituras e **desvio padrão amostral** (`n − 1`)
- **Erro** = média medida − referência; **correção** = −erro
- **u_A** (tipo A, repetibilidade) = desvio / √N
- **u_res** (tipo B, resolução, distribuição retangular) = resolução / (2·√3), com resolução de 0,0625 °C (DS18B20 em 12 bits)
- **u_ref** (tipo B, padrão de referência), valor declarado no código
- **u_c** (incerteza combinada) = √(u_A² + u_res² + u_ref²)
- **U** (incerteza expandida) = k · u_c, com **k = 2** (≈ 95 % de confiança)

### Exemplo de saída

```
data;hora;referencia_C;medido_C;erro_C
03/12/2026;17:02:04;25.00;25.31;0.31
...
# ===== RELATORIO DE CALIBRACAO =====
# Referencia (C): 25.000
# Media medida (C): 25.312
# Erro (medido - ref) (C): 0.312
# Correcao (C): -0.312
# Desvio padrao (C): 0.000
# u_A repetibilidade (C): 0.000
# u_res resolucao (C): 0.018
# u_ref padrao (C): 0.050
# u_c combinada (C): 0.053
# U expandida, k=2 (C): 0.106
# Resultado: erro = 0.312 +/- 0.106 C
# ====================================
```

## Como reproduzir

1. Abra o link da simulação no Wokwi (ou crie um projeto Arduino Uno e importe o `diagram.json`).
2. Instale as bibliotecas: **OneWire**, **DallasTemperature** e **RTClib**.
3. Cole o código de `sketch.ino` e inicie a simulação.
4. Clique no sensor DS18B20 para alterar a temperatura simulada e observe o erro e o relatório.

Parâmetros ajustáveis no início do código: `REFERENCIA_C`, `U_REF_C`, `RESOLUCAO_C`, `K_COBERT` e `N_LEITURAS`.

## Limitações

- **É uma simulação.** O sensor simulado não tem ruído, então com temperatura fixa o desvio padrão é zero e u_A é nulo. Em hardware real, u_A refletiria a repetibilidade do sensor.
- O valor de **u_ref (0,05 °C) é ilustrativo**. Em uma calibração real, ele vem do certificado do padrão utilizado.
- O balanço de incerteza considera apenas repetibilidade, resolução e padrão. Não inclui estabilidade do meio térmico, homogeneidade, deriva nem a exatidão do próprio sensor (o fabricante especifica cerca de ±0,5 °C para o DS18B20).
- **k = 2** é uma aproximação. Com apenas 10 leituras, o procedimento rigoroso usaria os graus de liberdade efetivos (Welch-Satterthwaite) e o fator t de Student.
- O intervalo entre linhas fica um pouco acima de 1 s por causa do tempo de conversão do sensor.
- O relógio é ajustado com a data/hora da compilação, e não por fonte externa.

## Próximos passos

- Gravação dos dados em cartão SD.
- Critério de aprovação/reprovação por tolerância.
- Múltiplos pontos de calibração e curva de correção.
- Versão em hardware real, com sensor de referência.

## Tecnologias

Arduino (C++), Wokwi, bibliotecas OneWire, DallasTemperature e RTClib.

## Autor

Marcos Bonfim de Souza: (https://www.linkedin.com/in/marcosbonfim/)

## Licença

MIT
