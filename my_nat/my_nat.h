#ifndef __MY_NAT_H__
#define __MY_NAT_H__
#include "ipv4_nat.h"

int set_randis_netif_status_callback(const char* netif_name);
extern ip_nat_entry_t nat_entry;
void remove_nat(void);
extern struct eth_device g_rndis_dev;
extern uint8_t disconnect_rndis_netif_flag;
#endif