#include <linux/module.h>
#include <linux/i2c.h>
#include <linux/kernel.h>
#include <linux/init.h>


#define RTC_SEC_REG     0x00
#define RTC_MIN_REG     0x01
#define RTC_HOUR_REG    0x02
#define RTC_DATE_REG    0x04
#define RTC_MONTH_REG   0x05
#define RTC_YEAR_REG    0x06

static int bcd_to_decimal(u8 val)
{
        return ((val >> 4) * 10) + (val & 0x0F);
}

static int rtc_probe(struct i2c_client *client,
                     const struct i2c_device_id *id)
{
        int sec, min, hour;
        int date, month, year;

        printk(KERN_INFO "RTC Driver Probe Called\n");

        sec   = bcd_to_decimal(i2c_smbus_read_byte_data(client, RTC_SEC_REG));
        min   = bcd_to_decimal(i2c_smbus_read_byte_data(client, RTC_MIN_REG));
        hour  = bcd_to_decimal(i2c_smbus_read_byte_data(client, RTC_HOUR_REG));

        date  = bcd_to_decimal(i2c_smbus_read_byte_data(client, RTC_DATE_REG));
        month = bcd_to_decimal(i2c_smbus_read_byte_data(client, RTC_MONTH_REG));
        year  = bcd_to_decimal(i2c_smbus_read_byte_data(client, RTC_YEAR_REG));

        printk(KERN_INFO "RTC TIME = %02d:%02d:%02d\n",
                        hour, min, sec);

        printk(KERN_INFO "RTC DATE = %02d/%02d/%02d\n",
                        date, month, year);

       

        return 0;
}

static int rtc_remove(struct i2c_client *client)
{
        printk(KERN_INFO "RTC Driver Removed\n");
        return 0;
}

static const struct of_device_id rtc_of_match[] = {
        { .compatible = "my,rtc" },
        { }
};

MODULE_DEVICE_TABLE(of, rtc_of_match);

static const struct i2c_device_id rtc_id[] = {
        { "myrtc", 0 },
        { }
};

MODULE_DEVICE_TABLE(i2c, rtc_id);

static struct i2c_driver rtc_driver = {
        .driver = {
                .name = "myrtc_driver",
                .of_match_table = rtc_of_match,
        },

        .probe = rtc_probe,
        .remove = rtc_remove,
        .id_table = rtc_id,
};

module_i2c_driver(rtc_driver);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Sai");
MODULE_DESCRIPTION("Custom I2C RTC Driver");
