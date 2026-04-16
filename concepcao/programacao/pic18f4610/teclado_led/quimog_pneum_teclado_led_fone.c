/*
//////////////////////////////////////////////////////////////////////////
INTERFACE QUIMOGRAFO/PENUMOGRAFO CIDEPELAB - CL035 - 

Versão do software: 1.0
09/02/2012

Autor: FAB
Descricao: Teste do teclado e LEDs

//////////////////////////////////////////////////////////////////////////
*/

#include <18F4610.h>
#DEVICE adc=10					//Define que o PIC usura um AD de 10 bits

#use delay(clock=20000000)

//#fuses HS

#FUSES NOWDT                    //No Watch Dog Timer
#FUSES HS                       //20MHz
#FUSES NOPUT                    //No Power Up Timer
                  

#FUSES NOWRT, NODEBUG
#FUSES PROTECT, NOLVP
#FUSES CPB						//Protege o codigo de leituras

//##################################################################
//##################################################################

#define kp 2					//Define a kp como uma constante de valor 1
#define ki 2					//Define a ki como uma constante de valor 1
#define t 1						//Define o t como uma constante de valor 1

#define led_x1 pin_d2			//LED do ganho 1
#define led_x5 pin_d3			//LED do ganho 5
#define led_x10 pin_d4			//LED do ganho 10
#define led_x50 pin_d5			//LED do ganho 50

#define led_reset pin_d6		//LED de indicativo para zerar (colocar no nivel 1V)
#define rele pin_d7				//RELE para chaveamento e tambem sinal para LED P/Q

#define l0 pin_b0				//Linha 0 (ou 1) do teclado

#define c0 pin_b4				//Coluna 0 - Tecla Ganho
#define c1 pin_b5				//Coluna 1 - Tecla Equipamento
#define c2 pin_b6				//Coluna 2 - Tecla Reset

//##################################################################
//##################################################################

boolean		posicao_equipamento;	//Armazena o estado de qual equipamento P ou Q

long int	auxiliar;				//Utilizado para auxiliar em calculos, contagens, etc
long int	intermediario;			//Utilizado para intermediar o valor float para o PWM
int			valor_adc;				//Recebe o valor da conversão do AD
int			posicao_ganho;			//Armazena a posicao do ganho
int			valor_coluna_0;
int			valor_coluna_1;
int			valor_coluna_2;
int			valor_tecla_equipamento;
int			valor_tecla_reset;

float sinal_atual;					//Recebe o valor atual do sinal
float sinal_anterior;				//Recebe o valor anterior do sinal
signed long int erro_atual;			//Recebe o erro atual = (sinal_atual - valor_equivalente_1V)
signed long int erro_anterior;		//Recebe o erro anteior = (sinal_anterior - valor_equivalente_1V)

signed long int parcela_a;			//Parcela referente ao kpe(n) - kp x erro_atual
signed long int parcela_b;
signed long int parcela_c;
signed long int parcela_d;

signed long int sinal_saida;		//Valor que deve ser colocado na saida para reduzir para 1V
									//=51 em 8 bits

signed long int sensor;				//Sinal do sensor


//##################################################################
//##################################################################
void escreve_display(int valor_ganho)
{

	switch(valor_ganho)
	{
		case 0:
				output_high(led_x1);
				output_low(led_x5);
				output_low(led_x10);
				output_low(led_x50);

				output_low(pin_d0);	//00 - Acionamento da chave analogica
				output_low(pin_d1);
				break;

		case 1:
				output_low(led_x1);
				output_high(led_x5);
				output_low(led_x10);
				output_low(led_x50);

				output_high(pin_d0);	//01 - Acionamento da chave analogica
				output_low(pin_d1);
				break;

		case 2:
				output_low(led_x1);
				output_low(led_x5);
				output_high(led_x10);
				output_low(led_x50);

				output_low(pin_d0);	//10 - Acionamento da chave analogica
				output_high(pin_d1);
				break;

		case 3:
				output_low(led_x1);
				output_low(led_x5);
				output_low(led_x10);
				output_high(led_x50);

				output_high(pin_d0);	//11 - Acionamento da chave analogica
				output_high(pin_d1);
				break;

		default:
				break;

	}
}

//##################################################################
//##################################################################

void main()
{

	set_tris_b(0xf0);							//Porto B de B0 a B3 = saidas para linhas
												//do teclado
												//Porto B de B4 a B7 = entradas para colunas
												//do teclado
	set_tris_a(0xff);							//Define todo o porto_A como entrada
	set_tris_c(0x00);							//Define todo o porto_C como saida
	set_tris_d(0x00);							//Define todo o porto_D como saida

	posicao_ganho = 0;							//Inicializa ganho na posicao x1 = 0
	posicao_equipamento = 0;

	output_low(l0);								//Ativa a linha 0
	output_low(rele);							//Inicia saida rele com valor 0
	output_low(led_reset);

	escreve_display(posicao_ganho);
 
/*
	erro_anterior = 0;							//Inicaliza o erro anterior com 0

	set_timer2(T2_DIV_BY_1);
	setup_timer_2(T2_DIV_BY_1, 248, 1);		//Verificar como funciona esta programacao

	setup_ccp1(CCP_PWM);						//Define a saida CPP1 como PWM

	setup_adc_ports(0x00);						//Todas as entradas como analogicas
												//VREF- = VSS
												//VREF+ = VDD

	set_adc_channel(0);							//Define o canal AN0
		
	setup_adc(ADC_CLOCK_DIV_4 | ADC_TAD_MUL_0);//

	delay_us(100);

	set_pwm1_duty(0);							//Forca um valor de saida para 0
	sinal_anterior = 0;
	erro_anterior = 200;						//Inicia o erro aterior como 1V = 200

	sinal_saida = READ_ADC();
	erro_atual = 200 - sinal_saida;

//	set_pwm1_duty(200);							//
	auxiliar = 0;								//Variavel auxiliar utilizada para determinar
												//o numero limite de interecoes

	//while(((erro_atual >=0) || (erro_atual <= 0)) && (auxiliar <= 500))
	while(auxiliar <= 2000)
	{

		//u(n) = kp[e(n)] + ki[e(n)] - kp[e(n-1)] + u(n-1)

		sinal_atual = erro_atual + erro_atual;
		sinal_atual = sinal_atual - erro_anterior;
		sinal_atual = sinal_atual / 500;
		sinal_atual = sinal_atual + sinal_anterior;
		
		erro_anterior = erro_atual;
		sinal_anterior = sinal_atual;

		sinal_atual = sinal_atual + 500;	//Ajustar para deslocar

		if(sinal_atual > 999)
		{
			sinal_atual = 999;				//Indicando a saturacao superior;
		}

		if(sinal_atual < 0)
		{
			sinal_atual = 0;				//Indicando a saturacao inferior;
		}

		intermediario = sinal_atual;

		set_pwm1_duty(intermediario);

		sinal_saida = READ_ADC();						//Le o canal AN0 do AD

		erro_atual = 200 - sinal_saida;

		auxiliar++;

		delay_us(200);

	}

*/


	while(1)
	{
		valor_coluna_0 = input(c0);					//Efetua a leitura do teclado
		valor_coluna_1 = input(c1);					//Efetua a leitura do teclado
		valor_coluna_2 = input(c2);					//Efetua a leitura do teclado
	
		if(!valor_coluna_0)							//Leitura da coluna 0
		{
			while(!valor_coluna_0)
			{		
				valor_coluna_0 = input(c0);					//Efetua a leitura do teclado
			}
			if(posicao_ganho < 3)
			{
				posicao_ganho++;							//
			}
			else
			{
				posicao_ganho = 0;							//
			}
			escreve_display(posicao_ganho);
		}

		if(!valor_coluna_1)							//Leitura da coluna 1 - Tecla Equipamento
		{
			while(!valor_coluna_1)
			{		
				valor_coluna_1 = input(c1);					//Efetua a leitura do teclado
			}
			if(!posicao_equipamento)
			{
				output_high(rele);
				posicao_equipamento = !posicao_equipamento;
			}
			else
			{
				output_low(rele);
				posicao_equipamento = !posicao_equipamento;
			}
			
		}


		if(!valor_coluna_2)							//Leitura da coluna 2 - Tecla Reset
		{
			while(!valor_coluna_2)
			{		
				valor_coluna_2 = input(c2);					//Efetua a leitura do teclado
			}
			output_high(led_reset);
			delay_ms(500);
			output_low(led_reset);
		}





	}


}