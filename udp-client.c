#include "udp-client.h"

static struct simple_udp_connection udp_conn;
static uint16_t current_seq = 0;

PROCESS(udp_client_process, "UDP Client");
AUTOSTART_PROCESSES(&udp_client_process);

PROCESS_THREAD(udp_client_process, ev, data)
{
	static struct etimer delay_timer;
	static uip_ipaddr_t dest_ipaddr;
	static uip_lladdr_t dest_mac; // Variável para guardar o MAC do Servidor no SKY

	PROCESS_BEGIN();

	printf("A iniciar Cliente UDP...\n");
	//simple_udp_register(&udp_conn, UDP_PORT, NULL, UDP_PORT, NULL);
	if(simple_udp_register(&udp_conn, UDP_PORT, NULL, UDP_PORT, NULL) == 0)
	{
		printf("[ERRO FATAL] Não foi possível registar a ligação UDP!\n");
	} else
	{
		printf("[OK] Ligação UDP registada com sucesso.\n");
	}

	// Esperar 30 segundos antes de fazer qualquer coisa!
    printf("[CLIENT] A aguardar que a rede estabilize...\n");
    etimer_set(&delay_timer, CLOCK_SECOND * 30);
    PROCESS_WAIT_EVENT_UNTIL(etimer_expired(&delay_timer));

	
		uip_create_linklocal_allnodes_mcast(&dest_ipaddr);

    printf("[CLIENT] Rede estabilizada. A iniciar sensores...\n");

		temp_start();


	while(1)
	{
		PROCESS_WAIT_EVENT();

			if((ev == event_temp_reading))
		{
			pacote_sensor_t *p_in = (pacote_sensor_t *)data;

			// Copiar os dados do sensor para um pacote local
			pacote_sensor_t pacote;
    		pacote.id = p_in->id;
    		pacote.value = p_in->value;
    		pacote.timestamp = p_in->timestamp;
			pacote.seq = ++current_seq;
			

			simple_udp_sendto(&udp_conn, &pacote, sizeof(pacote_sensor_t), &dest_ipaddr);
			printf("[CLIENT] PACKET POST Seq=%d\n", pacote.seq);


			energest_flush();
			printf("[ENERGEST] CPU: %lu | LPM: %lu | Listen: %lu | Transmit: %lu\n", 
			energest_type_time(ENERGEST_TYPE_CPU),
			energest_type_time(ENERGEST_TYPE_LPM),
			energest_type_time(ENERGEST_TYPE_LISTEN),
			energest_type_time(ENERGEST_TYPE_TRANSMIT));
		}
	}

	PROCESS_END();
}
