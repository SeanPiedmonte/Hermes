#include "Protocol.h"
#include "StockType.h"
#include "Parser.h"
#include "Reader.h"
#include "Error.h"
#include "packetizer.h"

void print_message(Message *msg) {
    switch (msg->Type) {
            case SYSTEM_EVENT_MESSAGE:
            case STOCK_DIRECTORY_MESSAGE:
            case STOCK_TRADING_ACTION_MESSAGE:
            case REG_SHO_SHORT_SALE_PRICE_TEST_RESTRICTED_INDICATOR:
            case MARKET_PARTICIPANT_POSITION_MESSAGE:
            case MARKET_WIDE_CIRCUIT_BREAKER_DECLINE_LEVEL_MESSAGE:
            case MARKET_WIDE_CIRCUIT_BREAKER_STATUS_MESSAGE:
            case QUOTING_PERIOD_UPDATE:
            case LULD_AUCTION_COLLAR:
            case OPERATIONAL_HALT:
            case ADD_ORDER_NO_MPID_ATTRIBUTION_MESSAGE:
                printf("ADD ORDER NO MPID: \n");
                printf("   TrackingNumber: %d\n", msg->TrackingNumber);
#ifdef __APPLE__
                printf("   Timestamp     : %llu\n", msg->Timestamp);
#else
                printf("   Timestamp     : %lu\n", msg->Timestamp);
#endif
                printf("   Stock         : %s\n", msg->Stock);
                printf("   StockLocate   : %d\n", msg->StockLocate);
                printf("   AddOrder\n");
#ifdef __APPLE__
                printf("      OrderReferenceNumber: %llu\n", msg->AddOrder.OrderReferenceNumber);
#else
                printf("      OrderReferenceNumber: %lu\n", msg->AddOrder.OrderReferenceNumber);
#endif
                printf("      BuySellIndicator    : %d\n", msg->AddOrder.BuySellIndicator);
                printf("      Shares              : %u\n", msg->AddOrder.Shares);
                printf("      Price               : %u\n", msg->AddOrder.Price);
                break; 
            case ADD_ORDER_MPID_ATTRIBUTION_MESSAGE:
                printf("ADD ORDER NO MPID: \n");
                printf("   TrackingNumber: %d\n", msg->TrackingNumber);
#ifdef __APPLE__            
                printf("   Timestamp     : %llu\n", msg->Timestamp);
#else
                printf("   Timestamp     : %lu\n", msg->Timestamp);
#endif
                printf("   Stock         : %s\n", msg->Stock);
                printf("   StockLocate   : %d\n", msg->StockLocate);
                printf("   AddOrder\n");
#ifdef __APPLE__
                printf("      OrderReferenceNumber: %llu\n", msg->AddOrder.OrderReferenceNumber);
#else
                printf("      BuySellIndicator    : %d\n", msg->AddOrder.BuySellIndicator);
#endif
                printf("      Shares              : %u\n", msg->AddOrder.Shares);
                printf("      Price               : %u\n", msg->AddOrder.Price);
                printf("      Attribution         : %s\n", msg->AddOrder.Attribution);
                break;
            case ADD_ORDER_ORDER_EXECUTED_MESSAGE:
            case ADD_ORDER_ORDER_EXECUTED_WITH_PRICE_MESSAGE:
            case ORDER_CANCEL_MESSAGE:
            case ORDER_DELETE_MESSAGE:
            case ORDER_REPLACE_MESSAGE:
            case TRADE_MESSAGE:
            case CROSS_TRADE_MESSAGE:
            case BROKEN_TRADE_MESSAGE:
            case NOII_MESSAGE:
            case RETAIL_INTEREST_MESSAGE:
            case DIRECT_LISTING_WITH_CAPITAL_RAISE_MESSAGE:
            default:
                printf("Error Not a Correct Message\n");
    }
}

void print_message_counts(void) {
            printf("SYSTEM_EVENT_MESSAGE: %llu\n", message_type_count[SYSTEM_EVENT_MESSAGE]);
            printf("STOCK_DIRECTORY_MESSAGE: %llu\n", message_type_count[STOCK_DIRECTORY_MESSAGE]);
            printf("STOCK_TRADING_ACTION_MESSAGE: %llu\n", message_type_count[STOCK_TRADING_ACTION_MESSAGE]);
            printf("REG_SHO_SHORT_SALE_PRICE_TEST_RESTRICTED_INDICATOR: %llu\n", message_type_count[REG_SHO_SHORT_SALE_PRICE_TEST_RESTRICTED_INDICATOR]);
            printf("MARKET_PARTICIPANT_POSITION_MESSAGE: %llu\n", message_type_count[MARKET_PARTICIPANT_POSITION_MESSAGE]);
            printf("MARKET_WIDE_CIRCUIT_BREAKER_DECLINE_LEVEL_MESSAGE: %llu\n", message_type_count[MARKET_WIDE_CIRCUIT_BREAKER_DECLINE_LEVEL_MESSAGE]);
            printf("MARKET_WIDE_CIRCUIT_BREAKER_STATUS_MESSAGE: %llu\n", message_type_count[MARKET_WIDE_CIRCUIT_BREAKER_STATUS_MESSAGE]);
            printf("QUOTING_PERIOD_UPDATE: %llu\n", message_type_count[QUOTING_PERIOD_UPDATE]);
            printf("LULD_AUCTION_COLLAR: %llu\n", message_type_count[LULD_AUCTION_COLLAR]);
            printf("OPERATIONAL_HALT: %llu\n", message_type_count[OPERATIONAL_HALT]);
            printf("ADD_ORDER_NO_MPID_ATTRIBUTION_MESSAGE: %llu\n", message_type_count[ADD_ORDER_NO_MPID_ATTRIBUTION_MESSAGE]);
            printf("ADD_ORDER_MPID_ATTRIBUTION_MESSAGE: %llu\n", message_type_count[ADD_ORDER_MPID_ATTRIBUTION_MESSAGE]);
            printf("ADD_ORDER_ORDER_EXECUTED_MESSAGE: %llu\n", message_type_count[ADD_ORDER_ORDER_EXECUTED_MESSAGE]);
            printf("ADD_ORDER_ORDER_EXECUTED_WITH_PRICE_MESSAGE: %llu\n", message_type_count[ADD_ORDER_ORDER_EXECUTED_WITH_PRICE_MESSAGE]);
            printf("ORDER_CANCEL_MESSAGE: %llu\n", message_type_count[ORDER_CANCEL_MESSAGE]);
            printf("ORDER_DELETE_MESSAGE: %llu\n", message_type_count[ORDER_DELETE_MESSAGE]);
            printf("ORDER_REPLACE_MESSAGE: %llu\n", message_type_count[ORDER_REPLACE_MESSAGE]);
            printf("TRADE_MESSAGE: %llu\n", message_type_count[TRADE_MESSAGE]);
            printf("CROSS_TRADE_MESSAGE: %llu\n", message_type_count[CROSS_TRADE_MESSAGE]);
            printf("BROKEN_TRADE_MESSAGE: %llu\n", message_type_count[BROKEN_TRADE_MESSAGE]);
            printf("NOII_MESSAGE: %llu\n", message_type_count[NOII_MESSAGE]);
            printf("RETAIL_INTEREST_MESSAGE: %llu\n", message_type_count[RETAIL_INTEREST_MESSAGE]);
            printf("DIRECT_LISTING_WITH_CAPITAL_RAISE_MESSAGE: %llu\n", message_type_count[DIRECT_LISTING_WITH_CAPITAL_RAISE_MESSAGE]);
}

Message zero_msg(void) {
    Message msg = {
        .TrackingNumber = 0,
        .Length = 0,
        .Timestamp = 0,
        .Stock = {0},
        .Type = NONE,
        .StockLocate = 0,
        .IF = ZERO,
        .Empty = 0
    };
    return msg;
}

int main(int argc, char **argv) {
    u64 pos = 0, leftover = 0, buf_size = 0, filled = 0;
    Result res = {Res,0,{0}};
    u64 i   = 0;
    u8 buffer[HOT_BUFFER_SIZE];
    u8 pkt_buf[PKT_SIZE];
    char *infile_str;
    FILE *infile;
    Message msg[103];
    Packet pkt;
    if (argc != 2) {
        printf("USAGE ./hermes <stream>\n");
        return 1;
    }
    infile_str = argv[1];

    infile = fopen(infile_str, "r");
    if (infile == NULL) {
        return -1;
    }

    do {
        filled = 0;
        buf_size = read_to_memory_from_file(infile, buffer+leftover, HOT_BUFFER_SIZE-leftover);
        filled = buf_size + leftover;
        while (pos < filled) {
            pkt = packetize(buffer+pos, filled-pos, pkt_buf, PKT_SIZE);
            if (pkt.size == 0) {
                break;
            }

            res = process_pkt(pkt.buffer, pkt.size, msg, 103);
            if (res.error) {
                return 1;
            }

            pos+=pkt.size;
            while (i < res.msg_count) {
                //print_message(&(msg[i]));
                i++;
            }
            i = 0;
        }
        leftover = filled - pos;
        shift_leftover(buffer, filled, leftover);
        pos = 0;
    } while (filled);
    
    print_message_counts();
}
