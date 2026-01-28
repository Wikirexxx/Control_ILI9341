#define STM32F405xx
#include "stm32f4xx.h"
#include <stdint.h>
#include "system_clock_driver.h"
#include "spi_driver.h"
#include "gpio_driver.h"
#include "pwm_driver.h"
#include "ILI9341_driver.h"

// borrar
#define divs_col_grafica 105
#define max_valor_eje_y 620
#define inicio_x_grafica 30
#define inicio_y_grafica 100
#define altura_grafica 200

// añadir a libreria
#define posx_float_rpmr 40
#define posy_float_rpmr 30
#define posx_float_rpme 40
#define posy_float_rpme 40
#define posx_float_time 40
#define posy_float_time 50
#define inc_col_data 2
#define offset_en_grafica 3
//Tenemos que pintar los datos puntos de grafica,RPMr,RPMe,Tiempo,Error abs

float rpmr_data = 4;
float rpme_data = 0;
float time_data = 0;
char val_step[5];        
uint32_t brillo = 300;

uint16_t vec_datar[divs_col_grafica];
uint16_t vec_datae[divs_col_grafica];
uint16_t posx_act_data = 0;
uint8_t i = 0;

void ini_pantalla(void);

int main(void)
{
    SystemClock_Config();
    ini_pantalla();
    val_step[4] = '\0';
    for(i = 0; i < divs_col_grafica; i++)
    {
        vec_datar[i] = (uint16_t)(((inicio_y_grafica + altura_grafica)-(0 * altura_grafica / max_valor_eje_y))-offset_en_grafica);
        vec_datae[i] = (uint16_t)(((inicio_y_grafica + altura_grafica)-(0 * altura_grafica / max_valor_eje_y))-offset_en_grafica);
    }   
    while (1) 
    {
        // Escribir RPMr
        ili_float_2_intstring(rpmr_data, val_step);
        draw_string(posx_float_rpmr, posy_float_rpmr, val_step, COLOR_BLANCO, COLOR_NEGRO);
        // Escribir RPMe
        ili_float_2_intstring(rpme_data, val_step);
        draw_string(posx_float_rpme, posy_float_rpme, val_step, COLOR_BLANCO, COLOR_NEGRO);
        // Escribir Tiempo
        ili_float_2_intstring(time_data, val_step);
        draw_string(posx_float_time, posy_float_time, val_step, COLOR_BLANCO, COLOR_NEGRO);
        
        //Procedimiento de grafica
        ili_draw_point4(posx_act_data * inc_col_data + inicio_x_grafica,  vec_datar[posx_act_data], COLOR_BLANCO); // Se borra el punto actual
        ili_draw_point4(posx_act_data * inc_col_data + inicio_x_grafica, (uint16_t)(((inicio_y_grafica + altura_grafica)-(rpmr_data * altura_grafica / max_valor_eje_y))-offset_en_grafica) , COLOR_ROJO); // Se dibuja el nuevo punto
        
        ili_draw_point4(posx_act_data * inc_col_data + inicio_x_grafica,  vec_datae[posx_act_data], COLOR_BLANCO); // Se borra el punto actual
        ili_draw_point4(posx_act_data * inc_col_data + inicio_x_grafica, (uint16_t)(((inicio_y_grafica + altura_grafica)-(rpme_data * altura_grafica / max_valor_eje_y))-offset_en_grafica) , COLOR_AZUL); // Se dibuja el nuevo punto
        
        vec_datar[posx_act_data] = (uint16_t)(((inicio_y_grafica + altura_grafica)-(rpmr_data * altura_grafica / max_valor_eje_y))-offset_en_grafica); // Se guarda el nuevo punto
        vec_datae[posx_act_data] = (uint16_t)(((inicio_y_grafica + altura_grafica)-(rpme_data * altura_grafica / max_valor_eje_y))-offset_en_grafica); // Se guarda el nuevo punto
        posx_act_data = posx_act_data + 1;
        if (posx_act_data >= divs_col_grafica)
        {
            posx_act_data = 0;
        }
        // Actualiza variables
        rpmr_data = rpmr_data + 4;
        if(rpmr_data > 620)
        {
            rpmr_data = 0.;
        }
        rpme_data = rpme_data + 4;
        if(rpme_data > 620)
        {
            rpme_data = 0;
        }
        time_data = time_data + 1;
        if(time_data > 500)
        {
            time_data = 0;
        }
        Delay_ms(50);

    }
}
void ini_pantalla(void)
{
    TFT_ctrl_gpio_init();
    pwm_pb0_tim3_init(10000, 450); // PWM Usado para brillo TFT
    SPI1_gpio_init();
    SPI1_init();
    reset_TFT();
    ILI9341_init();
    ili_plantilla_grafica();
}