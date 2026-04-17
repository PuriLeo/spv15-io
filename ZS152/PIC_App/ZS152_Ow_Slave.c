/*
 * @Description: 
 * @Version: 1.0
 * @Author: leo@purichip.com
 * @Date: 2026-03-14 23:41:15
 * @LastEditors: leo@purichip.com
 * @LastEditTime: 2026-03-22 15:15:19
 */
  /*C Lib*/
#include "stdint.h"

/*PL lib*/
#include  "kss.h"
#include  "msg.h"
#include  "dsm_api.h"

#include "log.h"
#define LOG_TAG_CONST       NORM
#define LOG_TAG             "[ZS152 OW]"
#include "app_config.h"

/*PIC lib*/
#include "PIC_HalHeader.h"
#include "PIC_AppHeader.h"

#if VC_INTERFACE_OW_ZS_EN


static vc_play_param_t  zs_play_param ;  //one wire play param
 



int zs_ow_slave_Init(void)
{
    OneWire_Init();   //onewire slave init 
    zs152_hal_init();  //zs152 hal init

    zs_play_param.play_cnt = 0;  //clear continuous play index
    zs_play_param.loop_cnt = 0;  //default not loop

    

    return 1;
}


void PraseZsOwData(void)
{
    if(ow_slave.flag_write_end == 1)
    {

        switch(ow_slave.data[0])  //根据协议第一字节命令不同，做不同的响应
        {
            case 0x55:    
                zs_play_param.play_index[0] = ow_slave.data[1]<<8 | ow_slave.data[2];  //播放索引，支持16位索引，理论上可以支持65536个文件
                zs_play_param.loop_cnt = 0;   //默认不循环，主机可以通过写VC_REG_LOOP寄存器来控制循环
                zs_play_param.play_cnt = 1;   //播放文件总数，至少为1
                log_info("zs_play_index:%d\r\n",zs_play_param.play_index[0]);
                VC_Play(&zs_play_param);  //play it
                break;
            case 0xA5:   //音量设置 

                if( (ow_slave.data[2] <= 0x0f))  // volume control ，16 steps
                {

                    VC_SetVolume(ow_slave.data[2]);  //Volume 0~15
                    log_info("zs_set_vol:%d\r\n",ow_slave.data[2]);
                }   
                else 
                if( ow_slave.data[2] == 0x10)
                {
                    VC_Play_Stop();  //stop play immediately
                }
                break;
            case 0x5A:   //连续播报，变长数据，第二字节为播报序列长度，后面跟着数据,播放索引为双字节
                    for(uint8_t i=0;i<ow_slave.data[1];i++)
                    {
                        zs_play_param.play_index[i] = ow_slave.data[2+i*2]<<8 | ow_slave.data[3+i*2];  //播放索引，支持16位索引，理论上可以支持65536个文件
                    
                    } 

                    zs_play_param.play_cnt = ow_slave.data[1];  //播放文件总数
                    log_info("zs_playcnt:%d\r\n",zs_play_param.play_cnt);
                    zs_play_param.loop_cnt = 0;   //默认不循环，主机可以通过写VC_REG_LOOP寄存器来控制循环
                    VC_Play(&zs_play_param);  //play it
                break;
            case 0xAA:
                log_info("io_data:0x%02X 0x%02X 0x%02X\r\n",ow_slave.data[0],ow_slave.data[1],ow_slave.data[2]);
                zs152_set_output(ow_slave.data[1]<<8 | ow_slave.data[2]);  //直接控制ZS152的IO输出
                break;
        
            default:
                break;
        }

         ow_slave.index = 0;  //clear index for next receive
         ow_slave.flag_write_end = 0 ;
         
    }
    
}


const vc_interface_t zs_ow_slave_interface = 
{
    .init = zs_ow_slave_Init,
    .deinit = NULL,
    .prase_data = PraseZsOwData,
};


#endif
