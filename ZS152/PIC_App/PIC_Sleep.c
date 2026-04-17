/*
 * @Description: 
 * @Version: 1.0
 * @Author: leo@purichip.com
 * @Date: 2026-02-07 12:39:45
 * @LastEditors: leo@purichip.com
 * @LastEditTime: 2026-03-20 02:29:08
 */
 /*C Lib*/
#include "stdint.h"

/*PL lib*/
#include  "kss.h"
#include  "msg.h"
#include  "delay.h"


#include "log.h"
#define LOG_TAG_CONST       NORM
#define LOG_TAG             "[PIC Sleep]"
#include "app_config.h"



/****************** PIC Sleep Mode API ******************/
#include  "VC_Comm.h"
#include "PIC_Sleep.h"
#include "OneWire_Slave.h"
#include "IIC_Slave.h"
#include "PIC_AppHeader.h"
#include "PIC_HalHeader.h"



void user_power_down(void)
{
    VC_SetPA(0);   //进入睡眠前关闭PA，节省功耗

    global_irq_disable();   // 关闭全局中断


    log_info("power_down..........\r\n");


    // 唤醒引脚配置
    const struct onoff_wakeup_pin onoff_pins[] =
    {
         // {.pull_select = ONOFF_Pull_Up_300K,.pin_select = GPIO_Pin_05},
          {.pull_select = ONOFF_Pull_Up_300K,.pin_select = VC_WAKE_PIN },
    };


  
    // 4组独立onoff，可独立配置，此处仅用一组
    const struct onoff_wakeup_param onoff_param =
    {
        .pins = (struct onoff_wakeup_pin *)onoff_pins,
        .pin_count = ARRAY_LEN(onoff_pins),
        .wakeup_group =     //use group 0
        {
            {
                .bmp_pin_sel =  (1 << VC_WAKE_PIN),
                .debounce_time = ONOFF_Debounce_Time_256us,
                .mutil_pin_op = ONOFF_OP_And,
                .event_edge = VC_TRIG_EDGE,
            },
            {
            },
            {
            },
            {
            },
        },
    };

    lpm_set_onoff((struct onoff_wakeup_param *)&onoff_param);    // 配置唤醒引脚

    delay_ms(1); //最好加入延时，防止电平抖动错误唤醒

    // 设置休眠时IOVCC
    pmu_siovcc_volt_set(SIOVCC_Volt_3v0);
    // 保持GPIO状态
    // pmu_gpio_latch_set(GPIO_Pin_00);

    zs152_hold_high();  //保持ZS152的IO口为高电平,只有设置 hold寄存器，在Sleep时才能保持高电平，否则将置拉高阻态 
    lpm_hibernate_enter();  // 进入休眠模式

}
