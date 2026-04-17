/*
 * @Description: 
 * @Version: 1.0
 * @Author: leo@purichip.com
 * @Date: 2026-02-06 15:42:08
 * @LastEditors: leo@purichip.com
 * @LastEditTime: 2026-03-15 03:26:38
 */

 #ifndef __VC_COMM_H__
 #define __VC_COMM_H__


#include "stdint.h"
#include "simple_play_file.h"



typedef struct 
{
    uint16_t play_index[256];  //播放文件索引数组，支持同时播放多个文件，如csp格式的多文件播放
    uint8_t  loop_cnt;     //循环次数
    uint8_t  play_cnt;     //播放文件总数

} vc_play_param_t;


typedef struct
{
    int (*init)();
    void (*deinit)();
    void (*prase_data)();
   

}  vc_interface_t;


// ===========================================Voice chip config===========================================
#define  VC_EN                     1     //Voice chip enable

//接口选择，单选
#define  VC_INTERFACE_IIC_EN       0   //IIC接口使能
#define  VC_INTERFACE_OW_EN        0    //单线接口使能
#define  VC_INTERFACE_UART_EN      0   //UART接口使能
#define  VC_INTERFACE_TWO_WIRE_EN  0    //双线接口使能
#define  VC_INTERFACE_OW_ZS_EN     1

#define  VC_SLEEP_EN                1   //睡眠使能
#define  VC_ENTER_SLEEP_DELAY_MS   5000  //进入睡眠前的延时，单位ms
#define  VC_SOFTTIMER_ID            0   //VC使用的软定时器ID，建议设置为0，避免与其他模块冲突
#define  VC_COMM_SOFTTIMER_ID       1   //VC通用软定时器ID，建议设置为1，避免与其他模块冲突



#if VC_INTERFACE_IIC_EN                              //如果使能了IIC接口，则睡眠唤醒引脚默认为IIC_SCL引脚，下降沿触发唤醒
#define VC_WAKE_PIN          IIC_WAKE_PIN
#define VC_TRIG_EDGE         ONOFF_Event_Edge_Fall
#endif

#if (VC_INTERFACE_OW_EN | VC_INTERFACE_OW_ZS_EN )                         //如果使能了OW接口，则睡眠唤醒引脚默认为OW引脚，上升沿触发唤醒
#define VC_WAKE_PIN          ONEWIRE_PIN
#define VC_TRIG_EDGE         ONOFF_Event_Edge_Fall
#endif

#if VC_INTERFACE_UART_EN
#define VC_WAKE_PIN          UART0_RX_PIN          //如果使能了UART接口，则睡眠唤醒引脚默认为UART0_RX引脚，上升沿触发唤醒
#define VC_TRIG_EDGE         ONOFF_Event_Edge_Rise
#endif










void VC_Comm_Init(void);
void VC_Comm_Deinit(void);
void VC_Comm_Prase_Data(void);

#if VC_SLEEP_EN
void VC_TimerStart(void);
void VC_TimerStop(void);
uint8_t VC_Sleep(void);
#endif

void VC_Play( vc_play_param_t *play_param);
void VC_Play_Stop(void);
void VC_Play_LoopCrtl(uint8_t loop_cnt);
void VC_SetVolume(uint8_t vol);
void VC_SetFreeFlag(uint8_t flag);
uint8_t VC_GetFreeFlag(void);
void VC_SetPA(bool en);

void VC_PlayFileEnd_Callback(void);

#endif //__VC_COMM_H__
