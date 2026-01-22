#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>


#include <signal.h>
#include <unistd.h>
#include <pthread.h>

#include <linux/input.h>

/*************************************************************/
/*Define some charecter process function
/*Author: Kunwei He
/*Date: 2026-01-19
/*************************************************************/

unsigned char play_valid = 0x00;
int CMD_Audio = 0;

int ppocr_Charecter_convert_Commond(char *res_char , int res_score)
{

    //play_valid++;
    if(res_score < 60)
    {
        printf("[Score is: %d] < 60, not a useful CMD!\r\n", res_score);
        return 0xFF;
    }
    else
    {   //Score >= 60%
        printf("[Score is: %d], useful CMD!\r\n", res_score);
    }

    if(strcmp(res_char, "ON") == 0)
    {
        if(play_valid == 0x00)
        {
            play_valid++;
            if(play_valid >= 65535) play_valid = 0x01;  //Prevent data overflow (KW 2026-01-19)
            printf("Start play music!\r\n");
            return 1;
        }

    }
    else if(strcmp(res_char, "OFF") == 0)
    {
        if(play_valid != 0x00)
        {
            play_valid = 0x00;
            printf("Stop play music!\r\n");
            return 0;
        }

    }
 
    return 0xFF;
}


void *audio_play_thread(void* arg)
{

    int ret;  //System call flag    

    switch(CMD_Audio)
    {
        case 1: //Play music
        {
            ret = system("gst-play-1.0 ./music/boat.mp3");
        }
        break;

        case 0: //exit player
        {
            //ret = system("kill -9 gst-play-1.0"); 
            ret = system("killall -9 gst-play-1.0"); 
        }
        break;

    }


    printf("system ret == %d\r\n", ret);    

}


void Media_Process(int mCMD)
{
    pthread_t audio_thread;   //pointor of pthread_t

    int ret;

    CMD_Audio = mCMD;  //Post the Audio control command

    // 创建音频播放线程
    ret = pthread_create(&audio_thread, NULL, audio_play_thread, NULL);
    if(ret != 0)
    {
        printf("Creat audio thread error! Error type == %d\r\n", ret);
        exit(-1);
    }
    //sleep(2);    

 /*  //Move this part to the thread_process: audio_play_thread()
    switch(mCMD)
    {
        case 1: //Play music
        {
            ret = system("gst-play-1.0 ./music/boat.mp3");
        }
        break;

        case 0: //exit player
        {
            ret = system("kill -9 gst-play-1.0");
        }
        break;

    }
    printf("system ret == %d\r\n", ret);
*/

}


