/* Endereços de Clock */
#define SIM_SCGC5   (*((volatile unsigned int*)0x40048038)) // Clocks das Portas (A, B, C, D, E)
#define SIM_SCGC6   (*((volatile unsigned int*)0x4004803C)) // Clocks de módulos (incluindo ADC)

/* Endereços dos Pinos (LEDs e ADC) */
#define PORTB_PCR19 (*((volatile unsigned int*)0x4004A04C)) // Controle Pino LED Verde
#define PORTD_PCR1  (*((volatile unsigned int*)0x4004C004)) // Controle Pino LED Azul
#define PORTE_PCR20 (*((volatile unsigned int*)0x4004D050)) // Controle Pino Analógico PTE20

/* Direção e Saída dos LEDs */
#define GPIOB_PDOR  (*((volatile unsigned int*)0x400FF040))
#define GPIOB_PDDR  (*((volatile unsigned int*)0x400FF054))
#define GPIOD_PDOR  (*((volatile unsigned int*)0x400FF0C0))
#define GPIOD_PDDR  (*((volatile unsigned int*)0x400FF0D4))

/* Endereços do ADC0 */
#define ADC0_SC1A   (*((volatile unsigned int*)0x4003B000)) // Controle e Status (Start / COCO)
#define ADC0_CFG1   (*((volatile unsigned int*)0x4003B008)) // Configuração 1 (Resolução e Clock)
#define ADC0_SC2    (*((volatile unsigned int*)0x4003B020)) // Configuração 2 (Trigger)
#define ADC0_RA     (*((volatile unsigned int*)0x4003B010)) // Registrador de Resultado

int main(void) {
    /* -------------------------------------------------------------
     * PASSO 1: CONFIGURAÇÃO DOS CLOCKS E PINOS (GPIO e ADC)
     * ------------------------------------------------------------- */
    
    // 1. Ativa clock para as Portas B (LED Verde), D (LED Azul) e E (ADC PTE20) [cite: 186]
    SIM_SCGC5 |= (1 << 10) | (1 << 12) | (1 << 13);
    
    // 2. Ativa clock para o módulo ADC0 [cite: 188]
    SIM_SCGC6 |= (1 << 27);

    // Configura Pinos 19 (PortB) e 1 (PortD) como GPIO (MUX = 1)
    PORTB_PCR19 = 0x100;
    PORTD_PCR1  = 0x100;
    
    // Configura o pino PTE20 para função analógica (MUX = 0) [cite: 187]
    PORTE_PCR20 = 0x00; 

    // Configura as direções dos LEDs como SAÍDA
    GPIOB_PDDR |= (1 << 19);
    GPIOD_PDDR |= (1 << 1);

    // Garante que ambos os LEDs comecem APAGADOS (Active Low = 1 apaga)
    GPIOB_PDOR |= (1 << 19);
    GPIOD_PDOR |= (1 << 1);


    /* -------------------------------------------------------------
     * PASSO 2: CONFIGURAÇÃO INICIAL DO ADC
     * ------------------------------------------------------------- */
    
    // Escolhe trigger por Software (0 no registrador) [cite: 191]
    ADC0_SC2 = 0x00;
    
    // Escolhe resolução de 12-bits (0x04) e fonte de clock padrão [cite: 192]
    ADC0_CFG1 = 0x04;


    /* -------------------------------------------------------------
     * PASSO 3: LOOP INFINITO (Aquisição Analógica e Controle)
     * ------------------------------------------------------------- */
    while (1) {
        
        // A. Seleciona o canal e Inicia a conversão [cite: 193]
        // PTE20 corresponde ao canal single-ended 0 (SE0). Escrever 0 inicia. [cite: 194]
        ADC0_SC1A = 0x00; 

        // B. Monitore o flag de fim de conversão (COCO - bit 7 do SC1A) [cite: 196]
        while (!(ADC0_SC1A & 0x80)) {
            // Espera travado aqui até a conversão terminar
        }

        // C. Leia o resultado da conversão [cite: 197]
        unsigned int valor_adc = ADC0_RA; 

        // D. Lógica de acendimento dos LEDs
        // Como a resolução é de 12 bits, os valores vão de 0 a 4095.
        // Próximo de 3.3V será algo próximo a 4095. Próximo de 0V será próximo a 0.
        
        if (valor_adc > 3800) { 
            // Valor próximo a 3.3V: Acender Azul, Apagar Verde
            GPIOD_PDOR &= ~(1 << 1);  // Liga Azul (0)
            GPIOB_PDOR |= (1 << 19);  // Desliga Verde (1)
        } 
        else if (valor_adc < 200) {
            // Valor próximo a 0V: Acender Verde, Apagar Azul
            GPIOB_PDOR &= ~(1 << 19); // Liga Verde (0)
            GPIOD_PDOR |= (1 << 1);   // Desliga Azul (1)
        } 
        else {
            // Valores intermediários: Manter os dois apagados
            GPIOB_PDOR |= (1 << 19);
            GPIOD_PDOR |= (1 << 1);
        }
        
        // O loop repete os passos para a próxima conversão [cite: 198]
    }

    return 0;
}