#include "app.h"
#include <stdio.h>
#include <string.h>
#include "freertos/FreeRTOS.h"
#include "freertos/semphr.h"
#include "driver/spi_master.h"
#include "esp_lcd_panel_io.h"
#include "esp_lcd_panel_ops.h"
#include "esp_lcd_panel_vendor.h"
#include "esp_timer.h"
#include "esp_heap_caps.h"

static SemaphoreHandle_t done;
static esp_lcd_panel_handle_t panel;
static bool sent(esp_lcd_panel_io_handle_t io,esp_lcd_panel_io_event_data_t *event,void *arg){
    BaseType_t wake=pdFALSE;
    xSemaphoreGiveFromISR(done,&wake);
    return wake==pdTRUE;
}
static void screen(void){
    done=xSemaphoreCreateBinary();
    assert(done);
    spi_bus_config_t bus={.mosi_io_num=11,.sclk_io_num=12,.miso_io_num=-1,
        .quadwp_io_num=-1,.quadhd_io_num=-1,.max_transfer_sz=240*240*2};
    ESP_ERROR_CHECK(spi_bus_initialize(SPI2_HOST,&bus,SPI_DMA_CH_AUTO));
    esp_lcd_panel_io_spi_config_t cfg={.cs_gpio_num=8,.dc_gpio_num=9,.pclk_hz=20000000,
        .trans_queue_depth=2,.lcd_cmd_bits=8,.lcd_param_bits=8,.on_color_trans_done=sent};
    esp_lcd_panel_io_handle_t io;
    ESP_ERROR_CHECK(esp_lcd_new_panel_io_spi((esp_lcd_spi_bus_handle_t)SPI2_HOST,&cfg,&io));
    esp_lcd_panel_dev_config_t dev={.reset_gpio_num=10,.rgb_ele_order=LCD_RGB_ELEMENT_ORDER_RGB,.bits_per_pixel=16};
    ESP_ERROR_CHECK(esp_lcd_new_panel_st7789(io,&dev,&panel));
    ESP_ERROR_CHECK(esp_lcd_panel_reset(panel));
    ESP_ERROR_CHECK(esp_lcd_panel_init(panel));
    ESP_ERROR_CHECK(esp_lcd_panel_invert_color(panel,true));
    ESP_ERROR_CHECK(esp_lcd_panel_disp_on_off(panel,true));
}
static const CubeApp *active;
static uint32_t elapsed;
static bool paused;
static void launch(const CubeApp *app){
    if(active)active->leave();
    active=app; elapsed=0; paused=false;
    if(active)active->enter();
    printf("AmberCube / %s\n",active?active->id:"Idle");
}
void app_main(void){
    screen();
    uint16_t *frame=heap_caps_malloc(240*240*2,MALLOC_CAP_DMA|MALLOC_CAP_INTERNAL);
    assert(frame);
    launch(&universe);
    int64_t last=esp_timer_get_time();
    for(;;){
        int64_t now=esp_timer_get_time();
        if(!paused)elapsed+=(now-last)/1000;
        last=now;
        int ch=getchar();
        if(ch==EOF)clearerr(stdin);
        else if(ch=='0')launch(NULL);
        else if(ch=='1')launch(&universe);
        else if(ch=='p')paused=!paused;
        else if(active)active->key(ch);
        if(active)active->draw(frame,elapsed);
        else memset(frame,0,240*240*2);
        ESP_ERROR_CHECK(esp_lcd_panel_draw_bitmap(panel,0,0,240,240,frame));
        if(!xSemaphoreTake(done,pdMS_TO_TICKS(1000)))ESP_ERROR_CHECK(ESP_ERR_TIMEOUT);
        vTaskDelay(pdMS_TO_TICKS(10));
    }
}
