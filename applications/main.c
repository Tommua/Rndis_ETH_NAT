/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2018-11-06     SummerGift   first version
 * 2018-11-19     flybreak     add stm32f407-atk-explorer bsp
 * 2023-12-03     Meco Man     support nano version
 */

#include <board.h>
#include <rtthread.h>
#include <drv_gpio.h>
#ifndef RT_USING_NANO
#include <rtdevice.h>
#endif /* RT_USING_NANO */

/* defined the LED0 pin: PF9 */
#define LED0_PIN    GET_PIN(F, 9)

#include <netif/ethernetif.h>
#include <lwip/netifapi.h>

int main(void)
{
    /* set LED0 pin mode to output */
    rt_pin_mode(LED0_PIN, PIN_MODE_OUTPUT);
		struct netif* netif_e0 = RT_NULL;
	
		while ((netif_e0 = netif_find("e0")) == RT_NULL && netif_is_link_up(netif_e0)) {
				rt_thread_mdelay(50);
    }
		
		void dhcpd_start(const char *netif_name);
		dhcpd_start("e0");
    while (1)
    {
        rt_pin_write(LED0_PIN, PIN_HIGH);
        rt_thread_mdelay(500);
        rt_pin_write(LED0_PIN, PIN_LOW);
        rt_thread_mdelay(500);
    }
}
