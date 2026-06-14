/* Definição dos endereços dos registradores para o KL25Z */
#define SIM_SCGC5   (*((volatile unsigned int*)0x40048038)) // Controle de Clock
#define PORTB_PCR19 (*((volatile unsigned int*)0x4004A04C)) // Controle do Pino 19 da Porta B
#define GPIOB_PDOR  (*((volatile unsigned int*)0x400FF040)) // Registrador de Saída de Dados
#define GPIOB_PDDR  (*((volatile unsigned int*)0x400FF054)) // Registrador de Direção de Dados

/* Função de espera fornecida */
void delayMs (int n) {
    int i, j;
    for (i = 0; i < n; i++)
        for (j = 0; j < 7000; j++) {}
}

int main(void) {
    /* (1) Habilitar clock da porta B */
    // O bit 10 do SIM_SCGC5 controla o clock da Porta B
    SIM_SCGC5 |= (1 << 10);

    /* (2) Configurar Pino 19 (Pin Control Register) */
    // Seta o MUX (Multiplexador) para a função alternativa 1 (GPIO)
    // Os bits de MUX são os bits 8, 9 e 10. O valor 0x100 coloca '1' no bit 8.
    PORTB_PCR19 = 0x100; 

    /* (3) Setar a direção do Pino */
    // Seta o bit 19 do PDDR para 1, configurando o pino como SAÍDA
    GPIOB_PDDR |= (1 << 19);

    /* Loop Infinito */
    while (1) {
        /* (4) Habilitar saída (Ligar o LED) */
        // Na placa KL25Z, os LEDs são Ativos em Nível Baixo (Active Low).
        // Portanto, enviamos '0' para ligar o LED.
        GPIOB_PDOR &= ~(1 << 19);

        /* (5) Função de espera */
        // Espera 1000 ms (1 segundo)
        delayMs(1000);

        /* (6) Desabilitar saída (Desligar o LED) */
        // Enviamos '1' para desligar o LED.
        GPIOB_PDOR |= (1 << 19);

        /* (7) Função de espera */
        // Espera 1000 ms (1 segundo)
        delayMs(1000);
        
        /* Repetir passos (4)-(7) pelo while(1) */
    }

    return 0;
}