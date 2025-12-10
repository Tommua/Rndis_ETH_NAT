#include "my_nat.h"


#include "lwipopts.h"

#include <netif/ethernetif.h>
#include <lwip/netifapi.h>
#include "lwip/apps/mdns.h"
#include "lwip/etharp.h"


ip_nat_entry_t nat_entry;

static void set_ip4_nat(void)
{
	static rt_uint8_t if_bound = 0;
	
	if(if_bound == 1)
	{	
		return;
	}
	
	struct netif *in_if = netif_find("e0");
	struct netif *out_if  = netif_find("u1");

	
	if(in_if == RT_NULL)
	{
			rt_kprintf("find e0 netif fail!\n");
			return;
	}
	
	if(out_if == RT_NULL)
	{
			rt_kprintf("find u1 netif fail!\n");
			return;
	}
	
	netif_set_default(out_if);
	
  nat_entry.out_if = out_if;
  nat_entry.in_if = in_if;
	
	// LAN nat info
  IP4_ADDR(&nat_entry.source_net, ip4_addr1(&in_if->ip_addr), ip4_addr2(&in_if->ip_addr), ip4_addr3(&in_if->ip_addr), 0);
  IP4_ADDR(&nat_entry.source_netmask, 255, 255, 255, 0);
	
	// WAN nat info
  IP4_ADDR(&nat_entry.dest_net, ip4_addr1(&out_if->ip_addr), ip4_addr2(&out_if->ip_addr), ip4_addr2(&out_if->ip_addr), 0);
	IP4_ADDR(&nat_entry.dest_netmask, 255, 255, 255, 0);

	ip_nat_add(&nat_entry);

	etharp_add_static_entry(&out_if->ip_addr, (struct eth_addr*)out_if->hwaddr);
	etharp_add_static_entry(&in_if->ip_addr, (struct eth_addr*)in_if->hwaddr);
	etharp_add_static_entry(&in_if->gw, (struct eth_addr*)in_if->hwaddr);
	
	rt_kprintf("======> add nat info finished!\n");
	
//	struct eth_addr *gw_mac = RT_NULL;
//	
//	do{
			etharp_request(out_if, &out_if->gw);
			rt_thread_mdelay(2000);
//			
//			const ip4_addr_t* addr_ret = RT_NULL;
//			size_t ret = etharp_find_addr(out_if, &out_if->gw, &gw_mac, &addr_ret);
//			if (ret > 0 && gw_mac != NULL) {
//					etharp_add_static_entry(&out_if->gw, gw_mac);
//					rt_kprintf("find %d.%d.%d.%d mac %d:%d:%d:%d:%d:%d\n", ip4_addr1(&out_if->gw), ip4_addr2(&out_if->gw), ip4_addr3(&out_if->gw), \
//											ip4_addr4(&out_if->gw), gw_mac->addr[0], gw_mac->addr[1], gw_mac->addr[2], gw_mac->addr[3], gw_mac->addr[4], gw_mac->addr[5]);
//					break;
//			}
//			
//			rt_kprintf("find %d.%d.%d.%d mac fail\n", ip4_addr1(&out_if->gw), ip4_addr2(&out_if->gw), ip4_addr3(&out_if->gw), ip4_addr4(&out_if->gw));
//	}while(gw_mac == RT_NULL);
	
//	struct eth_addr gw_hw_addr = {0x00,0x00,0xae,0xae,0xae,0xae};
//	etharp_add_static_entry(&out_if->gw, &gw_hw_addr);
}

void remove_nat(void)
{
		ip_nat_remove(&nat_entry);
}

int my_ip4_nat_input(struct pbuf *p, struct netif* ipn)
{
		return ip_nat_input(p);
}

rt_uint8_t my_ip4_nat_output_hook(struct pbuf *p)
{
	return ip_nat_out(p);
}

static void netif_status_cb(struct netif *n)
{
    if (!ip4_addr_isany_val(*netif_ip4_addr(n))) {
        rt_kprintf("bound! IP:%s\n", ip4addr_ntoa(netif_ip4_addr(n)));
				ip_nat_init();
				
				set_ip4_nat();
    }
}

int set_randis_netif_status_callback(const char* netif_name)
{
		struct netif *netif_u1 = RT_NULL;
    while ((netif_u1 = netif_find(netif_name)) == RT_NULL) {
        rt_thread_mdelay(50);
    }
		
    netif_set_status_callback(netif_u1, netif_status_cb);
    return 0;
}

