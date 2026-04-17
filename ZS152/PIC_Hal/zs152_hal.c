/*
 * @Description: 
 * @Version: 1.0
 * @Author: leo@purichip.com
 * @Date: 2026-03-15 00:00:20
 * @LastEditors: leo@purichip.com
 * @LastEditTime: 2026-03-22 02:00:00
 */

  /*C Lib*/
#include "stdint.h"

/*PL lib*/
#include  "kss.h"
#include  "msg.h"


#include "log.h"
#define LOG_TAG_CONST       NORM
#define LOG_TAG             "[zs hal]"
#include "app_config.h"

#include "PIC_HalHeader.h"

const uint8_t ZS152_IoMap[] = \
{
    GPIO_Pin_02,
    GPIO_Pin_03,
    GPIO_Pin_04,
    GPIO_Pin_05,
    GPIO_Pin_06,
    GPIO_Pin_07,
    GPIO_Pin_08,
    GPIO_Pin_09,
    GPIO_Pin_14,
    GPIO_Pin_15,
    GPIO_Pin_16,
    GPIO_Pin_17,
    GPIO_Pin_18,
    GPIO_Pin_20,
    GPIO_Pin_21,
    GPIO_Pin_22,
   
};


void zs152_hal_init(void)
{

	uint32_t hld_src = DEV_PMU->GPIO_HLD;

    for(uint32_t i=0;i<sizeof(ZS152_IoMap)/sizeof(ZS152_IoMap[0]) ;i++)
    {

        gpio_init_pin(ZS152_IoMap[i], GPIO_Mode_Output_DS_20mA);

       

        if((hld_src & (1ul<<ZS152_IoMap[i])) == 0)  //如果PMU保持功能未使能,一定是低电平，拉低它
        {
            gpio_reset_pin_output(ZS152_IoMap[i]); 
        }
        else 
        {
            gpio_set_pin_output(ZS152_IoMap[i]);   //必须先输出高电平，不然会有下探电平
            pmu_gpio_hold_clear(ZS152_IoMap[i]);  //如果PMU保持功能已使能，先清除保持功能，让它恢复到正常状态 

        }

      
        
    }

        //uint32_t a  = gpio_read_port_output()&0xfffff;

       // log_info("hld_src:0x%04X,after init io output:0x%03X\r\n",hld_src,a);
}


void zs152_set_output(uint16_t data)
{
    for(uint32_t i=0;i<sizeof(ZS152_IoMap)/sizeof(ZS152_IoMap[0]) ;i++)
    {
        if((data & (1ul<<i)) == 0)
        {
            gpio_reset_pin_output(ZS152_IoMap[i]); 
        }
        else
        {
            gpio_set_pin_output(ZS152_IoMap[i]); 
        }
    }

      // uint32_t a  = gpio_read_port_output()&0xfffff;
      // log_info("set zs152 output:0x%04X\r\n",a);
}


void zs152_hold_high(void)
{

    uint32_t high_src  = gpio_read_port_output()&0x7fffff;

   // log_info("high_src:0x%04X\r\n",high_src);

    for(uint32_t i=0;i<sizeof(ZS152_IoMap)/sizeof(ZS152_IoMap[0]) ;i++)
    {
        if((high_src & (1ul<<ZS152_IoMap[i])) != 0)
        {
            pmu_gpio_hold_set(ZS152_IoMap[i]);  //使能保持功能，让它保持在高电平状态
        }
    }
}
