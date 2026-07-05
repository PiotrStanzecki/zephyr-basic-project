#include <zephyr/kernel.h>
#include <zephyr/drivers/adc.h>
#include <zephyr/drivers/gpio.h>

#include <zephyr/sys/printk.h>

#define STACK_SIZE 1024

// ADC -----------------------------------------------------------------------------------------
#define ADC_NODE DT_PATH(zephyr_user)

static const struct adc_dt_spec adc_channel = ADC_DT_SPEC_GET(ADC_NODE);

int16_t sample_buf[1];

struct adc_sequence seq = {
    .buffer = sample_buf,
    .buffer_size = sizeof(sample_buf)
};


// GPIO ------------------------------------------------------------------------------------------

#define LED0_NODE DT_ALIAS(led0)

static const struct gpio_dt_spec led = GPIO_DT_SPEC_GET(LED0_NODE, gpios);






void adc_thread_entry(void *p1, void *p2, void *p3)
{
    while(1)
    {
        adc_read(adc_channel.dev, &seq);
        int32_t val = sample_buf[0];
        adc_raw_to_millivolts_dt(&adc_channel, &val);
        printk("Voltage : %f V \n", (double)val/1000.);
        k_msleep(1000);
    }
}


K_THREAD_DEFINE(adc_thread_id, STACK_SIZE, adc_thread_entry, NULL, NULL, NULL, 7, 0, 0);




void sec_thread_entry(void *p1, void *p2, void *p3)
{
    while(1)
    {
        printk("Cosikelonaraczys \n");
        k_msleep(1000);
    }
}

K_THREAD_DEFINE(sec_thread_id, STACK_SIZE, sec_thread_entry, NULL, NULL, NULL, 8, 0, 0);


void gpio_thread_entry(void *p1, void *p2, void *p3)
{
    while(1)
    {
        gpio_pin_toggle_dt(&led);
        k_msleep(1000);
    }
}

K_THREAD_DEFINE(gpio_thread_id, STACK_SIZE, gpio_thread_entry, NULL, NULL, NULL, 9, 0, 0);


int main()
{

    

    gpio_pin_configure_dt(&led, GPIO_OUTPUT_ACTIVE);
    adc_channel_setup_dt(&adc_channel);
    adc_sequence_init_dt(&adc_channel, &seq);

    while(1)
    {
        k_sleep(K_FOREVER);
    }
    return 0;
}