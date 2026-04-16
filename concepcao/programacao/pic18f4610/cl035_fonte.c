/*
//////////////////////////////////////////////////////////////////////////
INTERFACE QUIMOGRAFO/PENUMOGRAFO CIDEPELAB - EQXXX - 

Versão do software: 1.0
10/11/2011

Autor: FAB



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


//##################################################################
//##################################################################


long int	auxiliar;				//Utilizado para auxiliar em calculos, contagens, etc
long int	intermediario;			//Utilizado para intermediar o valor float para o PWM
int	valor_adc;						//Recebe o valor da conversão do AD

float sinal_atual;					//Recebe o valor atual do sinal
float sinal_anterior;		//Recebe o valor anterior do sinal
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



void main()
{

	set_tris_b(0x00);							//Define todo o porto_B como saida
	set_tris_a(0xff);							//Define todo o porto_A como entrada
	set_tris_c(0x00);							//Define todo o porto_C como saida
  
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
	output_high(pin_b0);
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

	output_low(pin_b0);

	while(1)
	{
		;
//		set_pwm1_duty(200);							//

///*

//*/
	}


}