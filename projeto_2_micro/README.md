<style>
p {
 text-align: justify;
 text-indent: 20px;
}
</style>

# Projeto 2 - Microcontroladores

<iframe src="https://drive.google.com/file/d/1csxQUXCH2yNUHfaTIAyRJEi-sjITG8tN/preview" width="100%" height="400px" allow="autoplay"></iframe>

## **1\. DESCRIÇÃO**

O projeto consiste no desenvolvimento de um sistema embarcado para monitorar e controlar, em escala de protótipo, as condições ambientais de uma estufa agrícola. O sistema utilizará um microcontrolador via Arduino Uno para realizar a leitura periódica de sensores e comandar atuadores de acordo com os valores medidos.

A temperatura e a umidade relativa do ar serão obtidas por meio de um sensor DHT. Quando a temperatura ultrapassar uma faixa de referência configurada, o sistema acionará um motor DC, que representará o exaustor, e um servomotor, que simulará a abertura de uma escotilha de ventilação. A intensidade do acionamento será ajustada de acordo com a temperatura medida, utilizando PWM para controlar a velocidade do motor e o brilho dos LEDs.

A luminosidade será monitorada por um fotorresistor (LDR). Quando o ambiente estiver pouco iluminado, o sistema aumentará gradualmente o brilho de um LED RGB, simulando uma iluminação complementar para a estufa.

Os dados de temperatura, luminosidade e estado dos atuadores serão apresentados em um display LCD. Caso a temperatura ultrapasse um limite crítico configurado, o sistema entrará em modo de emergência: manterá a ventilação no nível máximo, acionará um buzzer e exibirá um aviso no LCD, além de sinalizar a condição por meio da cor vermelha do LED RGB.

## **2\. OBJETIVOS**

Desenvolver um protótipo de sistema embarcado capaz de monitorar variáveis ambientais de uma estufa e controlar automaticamente mecanismos de ventilação e iluminação, com sinalização de condições críticas.

Objetivos específicos:

- Realizar a aquisição periódica de temperatura e umidade relativa do ar por meio de um sensor DHT.
- Medir a luminosidade ambiente utilizando um fotoresistor (LDR) e converter a leitura em um nível de iluminação para controle.
- Apresentar no display LCD as medições e o estado atual do sistema.
- Controlar a velocidade de um motor DC por PWM (exaustor).
- Controlar a posição de um servomotor para simular a abertura e o fechamento de uma escotilha de ventilação.
- Ajustar o brilho de um LED RGB conforme a luminosidade detectada e utilizar a cor vermelha como sinalização de emergência.
- Acionar um buzzer e priorizar a ventilação máxima quando a temperatura atingir o limite crítico.
- Validar o funcionamento por meio de testes práticos com variações controladas de temperatura e luminosidade.

## **3\. REQUISITOS**

### **3.1. Monitoramento e interface**

- Ler periodicamente a temperatura e umidade relativa do ar por meio do sensor DHT.
- Ler a luminosidade ambiente por meio do LDR (controle com Arduino).
- Exibir no LCD: temperatura, luminosidade (nível convertido) e estado dos atuadores (velocidade do exaustor e abertura da escotilha).
- Atualizar as informações periodicamente, sem exigir reinicialização do sistema.

### **3.2. Controle de ventilação**

- Quando a temperatura ultrapassar o limite de acionamento, aumentar progressivamente a velocidade do motor DC por PWM.
- Comandar o servomotor para variar a abertura da escotilha entre 0° e 90°, conforme a faixa de temperatura.
- Ao atingir a condição crítica, comandar a ventilação máxima.
- Utilizar módulo driver apropriado para acionar o motor DC. O motor não deverá ser alimentado diretamente por um pino do Arduino.

### **3.3. Controle de iluminação**

- Utilizar a leitura do LDR para identificar condições de baixa luminosidade.
- Aumentar o brilho do LED RGB quando a luminosidade diminuir e reduzir o brilho quando houver luz suficiente.
- Utilizar resistores limitadores de corrente nos canais do LED RGB.

### **3.4. Alarme e condição crítica**

- Definir um limite crítico de temperatura configurável no código.
- Quando esse limite for ultrapassado, acionar o buzzer, exibir uma mensagem de emergência no LCD, manter a ventilação máxima e sinalizar a emergência com o LED vermelho.
- Retornar ao modo normal somente após a temperatura ficar abaixo do limite de recuperação definido.

### **3.5. Parâmetros iniciais para demonstração**

- Como valores preliminares de teste podem ser adotados: início da ventilação acima de 28 °C e condição crítica acima de 40°C.

## **4\. LÓGICA DE OPERAÇÃO E DIAGRAMA DE ESTADOS**

O firmware será organizado em três estados principais (Figura 1). A cada ciclo, o microcontrolador realizará a leitura dos sensores, verificará as condições e atualizará os atuadores e o display.

<center>

**Figura 1\.** Diagrama de Estados do Sistema.  
![](imgs/diagrama.png)

</center>

**NORMAL**: temperatura abaixo do limite de acionamento. Motor desligado ou em velocidade mínima, escotilha fechada (ou em posição inicial) e iluminação ajustada conforme o LDR.

**VENTILAÇÃO**: temperatura acima do limite de acionamento e abaixo do limite crítico. A velocidade do exaustor e o ângulo da escotilha aumentam proporcionalmente à temperatura.

**EMERGÊNCIA**: temperatura igual ou superior ao limite crítico. Exaustor em potência máxima, escotilha totalmente aberta, buzzer acionado, LED vermelho e mensagem de emergência no LCD.

# **5\. VALIDAÇÃO**

A validação do sistema será feita de forma prática, simulando as variações climáticas naturais:

1\. **Teste de monitoramento:** ligar o sistema e verificar se temperatura, luminosidade e estado dos atuadores são atualizados e exibidos corretamente no LCD.

2\. **Teste térmico e de ventilação:** aproximar uma fonte de calor branda do sensor DHT. Ao ultrapassar o limite de acionamento, o sistema deverá aumentar a rotação do motor e abrir gradualmente a escotilha.

3\. **Teste de emergência:** elevar a temperatura até ultrapassar o limite crítico configurado. O sistema deverá comandar ventilação máxima, abrir totalmente a escotilha, acionar o buzzer, exibir o alerta no LCD e acender o LED na cor vermelha.

4\. **Teste de recuperação:** reduzir a temperatura e verificar se o sistema sai do estado de emergência e retorna gradualmente ao modo de ventilação ou normal.

5\. **Teste de luminosidade:** cobrir gradualmente o LDR. O brilho do LED RGB deverá aumentar à medida que a luminosidade detectada diminuir; ao iluminar novamente o sensor, o brilho deverá ser reduzido.

6\. Teste integrado: variar temperatura e luminosidade em sequência e verificar se o controle de ventilação, iluminação, display e alarme funcionam simultaneamente sem travamentos.

## **6\. EQUIPAMENTOS**

O projeto será implementado de forma física a partir da arquitetura validada previamente em ambiente de simulação no Tinkercad, cujo esquema de montagem é apresentado na Figura 2\. Como o simulador não possui um componente nativo equivalente ao sensor de temperatura e umidade DHT, adotou-se um potenciômetro conectado à entrada analógica para emular as variações térmicas no interior da estufa.

Conforme ilustrado na Figura 2, a topologia do circuito foi projetada para otimizar o uso das portas digitais do Arduino Uno e garantir estabilidade elétrica. Para isso, emprega-se o registrador de deslocamento 74HC595, que permite controlar o display LCD 16x2 utilizando apenas 3 pinos digitais, e o driver H-Bridge L293D, responsável por isolar a alimentação lógica de 5V (destinada ao microcontrolador, sensores e display) da alimentação externa de 9V dedicada ao motor DC, evitando quedas de tensão e ruídos durante o acionamento da hélice.

<center>

**Figura 2\.** Diagrama de montagem do CI da estufa no Tinkercad.  
![](imgs/simulacao.png)

</center>

A relação completa dos componentes necessários para a execução física do sistema, acompanhada de suas respectivas quantidades e funções no protótipo, é detalhada na Tabela 1\.

**Tabela 1\.** Componentes utilizados na montagem física do protótipo.

| COMPONENTE                    | QUANTIDADE | USO                                                                                                                  |
| :---------------------------- | :--------- | :------------------------------------------------------------------------------------------------------------------- |
| Arduino Uno                   | 1          | Placa de desenvolvimento com microcontrolador AVR ATmega328P                                                         |
| Protoboard                    | 2          | Montagem e interligação elétrica dos circuitos de sensores, interface e atuadores                                    |
| LCD 16x2                      | 1          | Exibição dos dados do sistema                                                                                        |
| Motor DC \+ Hélice            | 1          | Exaustor                                                                                                             |
| Servo Motor                   | 1          | Mecanismo de abertura da escotilha de ventilação                                                                     |
| LED RGB                       | 1          | Iluminação da estufa                                                                                                 |
| Sensor DHT                    | 1          | Leitura de temperatura e umidade na estufa                                                                           |
| Fotorresistor LDR             | 1          | Leitura de luminosidade na estufa                                                                                    |
| Buzzer passivo                | 1          | Emissão de alerta sonoro em condições críticas                                                                       |
| 74HC595                       | 1          | 8-Bit Shift Register para controlar o LCD com apenas 3 pinos do Arduino                                              |
| L293D                         | 1          | Driver de motor H-bridge para controle do motor DC                                                                   |
| Bateria 9V                    | 1          | Alimentação externa do motor DC (via pino VCC2 do L293D)                                                             |
| Resistores (220Ω, 1kΩ e 10kΩ) | 7          | Limitação de corrente (LED RGB, luz de fundo do LCD e buzzer), ajuste de contraste do LCD e divisor de tensão do LDR |

## 7. IMPLEMENTAÇÃO

![](imgs/impl.png)
