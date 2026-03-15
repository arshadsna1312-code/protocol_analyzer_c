#include <stdio.h>
#include <pcap.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>
#include <netinet/udp.h>
#include <netinet/ip_icmp.h>
#include <net/ethernet.h>
#include <arpa/inet.h>

void packet_handler(u_char *args,const struct pcap_pkthdr *header,const u_char *packet)
{
    struct ether_header *eth = (struct ether_header*)packet;

    if(ntohs(eth->ether_type)==ETHERTYPE_IP)
    {
        struct ip *ip_hdr = (struct ip*)(packet + sizeof(struct ether_header));

        printf("\n===== IP Packet Detected =====\n");

        printf("Source IP: %s\n", inet_ntoa(ip_hdr->ip_src));
        printf("Destination IP: %s\n", inet_ntoa(ip_hdr->ip_dst));

        switch(ip_hdr->ip_p)
        {
            case IPPROTO_TCP:
                printf("Protocol: TCP\n");
                break;

            case IPPROTO_UDP:
                printf("Protocol: UDP\n");
                break;

            case IPPROTO_ICMP:
                printf("Protocol: ICMP\n");
                break;

            default:
                printf("Protocol: Other\n");
                break;
        }

        printf("Packet Length: %d bytes\n", header->len);
        printf("-----------------------------\n");
    }
}

int main()
{
    char errbuf[PCAP_ERRBUF_SIZE];

    char *dev = pcap_lookupdev(errbuf);

    if(dev == NULL)
    {
        printf("Error finding device: %s\n", errbuf);
        return 1;
    }

    printf("Listening on interface: %s\n", dev);

    pcap_t *handle = pcap_open_live(dev, BUFSIZ, 1, 1000, errbuf);

    if(handle == NULL)
    {
        printf("Couldn't open device: %s\n", errbuf);
        return 1;
    }

    pcap_loop(handle, 0, packet_handler, NULL);

    pcap_close(handle);

    return 0;
}
