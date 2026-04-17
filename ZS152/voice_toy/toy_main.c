/*
 * @Description: 
 * @Version: 1.0
 * @Author: leo@purichip.com
 * @Date: 2026-03-14 23:27:55
 * @LastEditors: leo@purichip.com
 * @LastEditTime: 2026-03-22 13:42:27
 */
/**
* @file  		toy_main.c
* @brief     	TBD
* @details		TBD
* @author      	阿木
* @date        	2024-10-10 14:51
* @version     	V0.0
* @copyright    Copyright (c) 2017-2024  SpaceTouch Inc.
*/

#include "toy_main.h"
#include "toy_music.h"
#include "toy_midi_ctrl.h"

#include "decoder_api.h"
#include "dsm_api.h"
#include "toy_softoff.h"
#include "msg.h"

#define LOG_TAG_CONST       NORM
#define LOG_TAG             "[normal]"
#include "log.h"
#include "app_config.h"

volatile u8 work_mode;

void app_next_mode(void)
{
    work_mode++;
    
    if (work_mode >= MAX_MODE) {
        work_mode = TOY_MUSIC;
    }
}

void app(void)
{
	log_info("ZS152 App run!\n");
    work_mode = TOY_MUSIC;
    /* work_mode = TOY_MIDI; */
    //work_mode = TOY_MIDI_KEYBOARD;
    /* work_mode = TOY_SPEAKER; */
    /* work_mode = TOY_LINEIN; */
    /* work_mode = TOY_RECORD; */
    /* work_mode = TOY_IDLE; */
    while(1)
    {
    	clear_all_message();

    	switch (work_mode)
    	{
#if SIMPLE_DEC_EN
        case TOY_MUSIC:
            toy_music_app();
            break;
#endif
#if defined(DECODER_MIDI_CTRL_EN) && (DECODER_MIDI_CTRL_EN)
        case TOY_MIDI_KEYBOARD:
        	toy_midi_keyboard_app();
            break;
#endif
        case TOY_SOFTOFF:
            toy_softoff();
            break;

        default:
            work_mode++;
            if (work_mode >= MAX_MODE) {
                work_mode = TOY_MUSIC;
            }
            break;
    	}
    }
}
