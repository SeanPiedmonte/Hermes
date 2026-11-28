#include "Parser.h"
#include "StockType.h"

Result parse_header(u8 *buffer, u64 len, u64 offset, Message *msg) {
    Result res = {0,0};
    if (len - offset < 13 && len - offset != 0) {
        res.error = ERROR_TRUNCATED_MESSAGE;
        res.buf_pos = offset;
        return res; 
    } else if (len - offset == 0) {
        res.error = ERROR_ZERO_HEADER_LEN;
        return res;
    }
    
    msg->Length = static_cast<u16>((buffer[offset] << 8) | buffer[offset+1]);
    msg->Type = (MessageType)buffer[offset+2];
    msg->StockLocate = static_cast<u16>(buffer[offset+3] << 8 | buffer[offset+4]);
    msg->TrackingNumber = be16_extract(buffer[offset+5], buffer[offset+6]);
    msg->Timestamp = be48_extract(&buffer[offset+7]);
    return res;
}

Result extract_stock(u8 *buffer, u64 len, u64 offset, u8 *stock) {
    u64 i = 0;
    Result res = {0,0};
    if (len < 8) {
        res.error = 1;
        return res;
    }
   
    // having to take in all 8 bytes while I figure out why the ' ' portion is nonexistent
    printf("Buffer: %llu\n", offset);
    while (/*buffer[offset+i] != ' ' &&*/ i < 8) {
        printf("%02x ", buffer[offset+i]);
        stock[i] = buffer[offset+i];
        i++;
    }
    printf("\n");
    stock[i] = '\0';
    return res;
}

Result parse_add_message(u8 *buffer, u64 len, u64 offset, Message *msg) {
    Result res = {0,0};
    msg->AddOrder.OrderReferenceNumber = be64_extract(&buffer[offset]);
    msg->AddOrder.BuySellIndicator = buffer[offset+8];
    msg->AddOrder.Shares           = be32_extract(&buffer[offset+9]);
    res = extract_stock(buffer, len, offset+13, msg->Stock);
    msg->AddOrder.Price = be32_extract(&buffer[offset+21]);
    msg->AddOrder.Attribution[0] = buffer[offset+25];  
    msg->AddOrder.Attribution[1] = buffer[offset+26];  
    msg->AddOrder.Attribution[2] = buffer[offset+27];  
    msg->AddOrder.Attribution[3] = buffer[offset+28];  
    return res;
}

Result process_message(u8 *buffer, u64 len, Message *msg, u8 *truncated_buffer) {
    u64 offset = 0; 
    Result res = {0,0};
    i32 pos = 0;
    while (offset < len) {
        res = parse_header(buffer, len, offset, msg);
        if (res.error) {
            return res;
        }
    
        /*printf("MSG LENGTH: %d\n", msg->Length);
        printf("LEN: %llu\n", 2+len);
        printf("OFFSET: %llu\n", offset);
        printf("LEN-OFFSET: %llu\n", (2+len) - offset);
        if (msg->Length+2 > (len) - offset) {
            while (offset < len) {
                printf("POS: %d, OFFSET: %llu\n", pos, offset);
                truncated_buffer[pos++] = buffer[offset++];
            }
            res.error = ERROR_TRUNCATED_MESSAGE;
            res.buf_pos = offset;
            return res;
        }*/
        offset+=ITCH_HEADER_SIZE;

        switch (msg->Type) {
            case SYSTEM_EVENT_MESSAGE:
                offset++;
                printf("SYSTEM_EVENT_MESSAGE\n");
                break;
            case STOCK_DIRECTORY_MESSAGE:
                offset += STOCK_DIRECTORY_MESSAGE_SIZE;
                printf("STOCK_DIRECTORY_MESSAGE\n");
                break;
            case STOCK_TRADING_ACTION_MESSAGE:
                offset += STOCK_TRADING_ACTION_MESSAGE_SIZE;
                printf("STOCK_TRADING_ACTION_MESSAGE\n");
                break;
            case REG_SHO_SHORT_SALE_PRICE_TEST_RESTRICTED_INDICATOR:
                offset += REG_SHO_SHORT_SALE_PRICE_TEST_RESTRICTED_INDICATOR_SIZE;
                printf("REG_SHO_SHORT_SALE_PRICE_TEST_RESTRICTED_INDICATOR\n");
                break;
            case MARKET_PARTICIPANT_POSITION_MESSAGE:
                printf("MARKET_PARTICIPANT_POSITION_MESSAGE\n");
                offset += MARKET_PARTICIPANT_POSITION_MESSAGE_SIZE;
                break;
            case MARKET_WIDE_CIRCUIT_BREAKER_DECLINE_LEVEL_MESSAGE:
                printf("MARKET_WIDE_CIRCUIT_BREAKER_DECLINE_LEVEL_MESSAGE\n");
                offset += MARKET_WIDE_CIRCUIT_BREAKER_DECLINE_LEVEL_MESSAGE_SIZE;
                break;
            case MARKET_WIDE_CIRCUIT_BREAKER_STATUS_MESSAGE:
                printf("MARKET_WIDE_CIRCUIT_BREAKER_STATUS_MESSAGE\n");
                offset += MARKET_WIDE_CIRCUIT_BREAKER_STATUS_MESSAGE_SIZE;
                break;
            case QUOTING_PERIOD_UPDATE:
                printf("QUOTING_PERIOD_UPDATE\n");
                offset += QUOTING_PERIOD_UPDATE_SIZE;
                break;
            case LULD_AUCTION_COLLAR:
                printf("LULD_AUCTION_COLLAR\n");
                offset += LULD_AUCTION_COLLAR_SIZE;
                break;
            case OPERATIONAL_HALT:
                printf("OPERATIONAL_HALT\n");
                offset += OPERATIONAL_HALT_SIZE;
                break;
            case ADD_ORDER_NO_MPID_ATTRIBUTION_MESSAGE:
                /*res = parse_header(buffer, len, offset, msg);
                offset+=ITCH_HEADER_SIZE;*/
                msg->Type = ADD_ORDER_NO_MPID_ATTRIBUTION_MESSAGE;
                res = parse_add_message(buffer, len, offset, msg);
                print_message(msg);
                offset += ADD_ORDER_NO_MPID_SIZE;
                break;
            case ADD_ORDER_MPID_ATTRIBUTION_MESSAGE:
                /*res = parse_header(buffer, len, offset, msg);
                offset+=ITCH_HEADER_SIZE;*/
                msg->Type = ADD_ORDER_MPID_ATTRIBUTION_MESSAGE;
                res = parse_add_message(buffer, len, offset, msg);
                print_message(msg);
                offset += ADD_ORDER_MPID_SIZE;
                break;
            case ADD_ORDER_ORDER_EXECUTED_MESSAGE:
                printf("ADD_ORDER_ORDER_EXECUTED_MESSAGE\n");
                offset += ADD_ORDER_ORDER_EXECUTED_MESSAGE_SIZE;
                break;
            case ADD_ORDER_ORDER_EXECUTED_WITH_PRICE_MESSAGE:
                printf("ADD_ORDER_ORDER_EXECUTED_WITH_PRICE_MESSAGE\n");
                offset += ADD_ORDER_ORDER_EXECUTED_WITH_MESSAGE_SIZE;
                break;
            case ORDER_CANCEL_MESSAGE:
                printf("ORDER_CANCEL_MESSAGE\n");
                offset += ORDER_CANCEL_MESSAGE_SIZE;
                break;
            case ORDER_DELETE_MESSAGE:
                printf("ORDER_DELETE_MESSAGE\n");
                offset += ORDER_DELETE_MESSAGE_SIZE;
                break;
            case ORDER_REPLACE_MESSAGE:
                printf("ORDER_REPLACE_MESSAGE\n");
                offset += ORDER_REPLACE_MESSAGE_SIZE;
                break;
            case TRADE_MESSAGE:
                printf("TRADE_MESSAGE\n");
                offset += TRADE_MESSAGE_SIZE;
                break;
            case CROSS_TRADE_MESSAGE:
                printf("CROSS_TRADE_MESSAGE\n");
                offset += CROSS_TRADE_MESSAGE_SIZE;
                break;
            case BROKEN_TRADE_MESSAGE:
                printf("BROKEN_TRADE_MESSAGE\n");
                offset += BROKEN_TRADE_MESSAGE_SIZE;
                break;
            case NOII_MESSAGE:
                printf("NOII_MESSAGE\n");
                offset += NOII_MESSAGE_SIZE;
                break;
            case RETAIL_INTEREST_MESSAGE:
                printf("RETAIL_INTEREST_MESSAGE\n");
                offset += RETAIL_INTEREST_MESSAGE_SIZE;
                break;
            case DIRECT_LISTING_WITH_CAPITAL_RAISE_MESSAGE:
                printf("DIRECT_LISTING_WITH_CAPITAL_RAISE_MESSAGE\n");
                offset += DIRECT_LISTING_WITH_CAPITAL_RAISE_MESSAGE_SIZE;
                break;
            default:
                printf("Error Not a Correct Message\n");
        }
    }

    return res;
}
