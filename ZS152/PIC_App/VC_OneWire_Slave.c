/*
 * @Description: 
 * @Version: 1.0
 * @Author: leo@purichip.com
 * @Date: 2026-02-06 16:49:20
 * @LastEditors: leo@purichip.com
 * @LastEditTime: 2026-03-22 02:23:39
 */

 #include "stdint.h" 


#include "kss.h"
#include "delay.h"  
#include "msg.h"


#define LOG_TAG_CONST       NORM
#define LOG_TAG             "[VC OW]"
#include "log.h"
#include "app_config.h"

#include "OneWire_Slave.h"
#include "VC_OneWire_Slave.h"
#include  "VC_Comm.h"
#include  "dsm_api.h"

#include "PIC_Common.h"



static vc_play_param_t  ow_play_param ;  //one wire play param


/// @brief init onewire slave
/// @param  none
/// @return 1:success, 0:fail
int VC_OneWire_Slave_Init(void)
{
    OneWire_Init();   //onewire slave init 

    ow_play_param.play_cnt = 0;  //clear continuous play index
    ow_play_param.loop_cnt = 0;  //default not loop
    SoftTimer_Stop(VC_COMM_SOFTTIMER_ID);
    return 1;
}

/// @brief prase onewire data
/// @param  none
/// @return none    
void PraseOneWireData(void)
{


}

/// @brief onewire slave interface
const vc_interface_t vc_onewire_slave_interface = {
    .init = VC_OneWire_Slave_Init,
    .deinit = onewire_slave_deinit,
    .prase_data = PraseOneWireData,
};
