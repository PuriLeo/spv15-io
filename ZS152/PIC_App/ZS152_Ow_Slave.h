/*
 * @Description: 
 * @Version: 1.0
 * @Author: leo@purichip.com
 * @Date: 2026-03-14 23:41:28
 * @LastEditors: leo@purichip.com
 * @LastEditTime: 2026-03-15 01:18:31
 */
#ifndef __ZS152_OW_SLAVE_H__
#define __ZS152_OW_SLAVE_H__


typedef struct
{
  uint8_t sof_flag;
  uint8_t rbuf[32];
  uint8_t data_len;
  uint8_t index;

} zs152_ow_rec_t ;



extern const vc_interface_t zs_ow_slave_interface;








#endif // __ZS152_OW_SLAVE_H__  