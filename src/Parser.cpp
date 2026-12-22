#include "Parser.h"
#include "Error.h"
#include "StockType.h"

i32 parse_header(u8 *buffer, u64 len, u64 offset, Message *msg) {
    i32 res = 0;
    if (len - offset == 0 || offset + ITCH_HEADER_SIZE > len) {
        ////("PARSE HEADER NEG HEADER ISSUE\n");
        res = ERROR_NEG_HEADER_LEN;
        return res;
    }
    
    msg->Length = static_cast<u16>((buffer[offset] << 8) | buffer[offset+1]);
    if (offset + 2 + msg->Length > len) {
        res = ERROR_MESSAGE_OVERFLOW;
        return res;
    }

    msg->Type = (MessageType)buffer[offset+2];
    msg->StockLocate = static_cast<u16>(buffer[offset+3] << 8 | buffer[offset+4]);
    msg->TrackingNumber = be16_extract(buffer[offset+5], buffer[offset+6]);
    msg->Timestamp = be48_extract(&buffer[offset+7]);
    return res;
}

i32 extract_stock(u8 *buffer, u64 len, u64 offset, u8 *stock) {
    u64 i = 0;
    i32 res = 0;
    if (len < 8) {
        res = 1;
        return res;
    }
   
    // having to take in all 8 bytes while I figure out why the ' ' portion is nonexistent
    while (/*buffer[offset+i] != ' ' &&*/ i < 8) {
        stock[i] = buffer[offset+i];
        i++;
    }
    stock[i] = '\0';
    return res;
}

i32 parse_add_message(u8 *buffer, u64 len, u64 offset, Message *msg) {
    i32 res = 0;
    if (msg->Length-ITCH_HEADER_SIZE+2 != ADD_ORDER_NO_MPID_SIZE && 
        msg->Length-ITCH_HEADER_SIZE+2 != ADD_ORDER_MPID_SIZE) {
        ////("LENGTH: %d\n", msg->Length);
        res = ERROR_INVALID_MSG_LENGTH;
        return res; 
    }

    msg->AddOrder.OrderReferenceNumber = be64_extract(&buffer[offset]);
    msg->AddOrder.BuySellIndicator = buffer[offset+8];
    msg->AddOrder.Shares           = be32_extract(&buffer[offset+9]);
    res = extract_stock(buffer, len, offset+13, msg->Stock);
    msg->AddOrder.Price = be32_extract(&buffer[offset+21]);
    return res;
}

Result process_pkt(u8 *buffer, u64 len, Message *msg, u64 msg_size) {
    Result res = {Res, 0, {0}};
    u64 msg_count = 0, offset = 0; 
    i32 i = 0;
    while (offset < len && msg_count < msg_size) {
        ////("Iteration: %d\n", i++);
        res.error = process_message(buffer, len, &offset, &msg[msg_count]);
        if (res.error) {
            return res;
        }
        msg_count++;
    }

    res.msg_count = msg_count;
    return res;
}

i32 process_message(u8 *buffer, u64 len, u64 *offset, Message *msg) {
    i32 res = 0;
    res = parse_header(buffer, len, *offset, msg);
    if (res) {
        return res;
    }

    (*offset)+=ITCH_HEADER_SIZE;
    
    switch (msg->Type) {
        case SYSTEM_EVENT_MESSAGE:
            message_type_count[SYSTEM_EVENT_MESSAGE]++;
            if ((*offset) > msg->Length-ITCH_HEADER_SIZE) {
                res = ERROR_MESSAGE_OVERFLOW;
                return res;
            }
            msg->EventCode = (SystemEvent)buffer[(*offset)];
            (*offset)++;
            ////("SYSTEM_EVENT_MESSAGE\n");
            break;
        case STOCK_DIRECTORY_MESSAGE:
            message_type_count[STOCK_DIRECTORY_MESSAGE]++;
            (*offset) += STOCK_DIRECTORY_MESSAGE_SIZE;
            ////("STOCK_DIRECTORY_MESSAGE\n");
            break;
        case STOCK_TRADING_ACTION_MESSAGE:
            message_type_count[STOCK_TRADING_ACTION_MESSAGE]++;
            (*offset) += STOCK_TRADING_ACTION_MESSAGE_SIZE;
            ////("STOCK_TRADING_ACTION_MESSAGE\n");
            break;
        case REG_SHO_SHORT_SALE_PRICE_TEST_RESTRICTED_INDICATOR:
            message_type_count[REG_SHO_SHORT_SALE_PRICE_TEST_RESTRICTED_INDICATOR]++;
            (*offset) += REG_SHO_SHORT_SALE_PRICE_TEST_RESTRICTED_INDICATOR_SIZE;
            ////("REG_SHO_SHORT_SALE_PRICE_TEST_RESTRICTED_INDICATOR\n");
            break;
        case MARKET_PARTICIPANT_POSITION_MESSAGE:
            message_type_count[MARKET_PARTICIPANT_POSITION_MESSAGE]++;
            //("MARKET_PARTICIPANT_POSITION_MESSAGE\n");
            (*offset) += MARKET_PARTICIPANT_POSITION_MESSAGE_SIZE;
            break;
        case MARKET_WIDE_CIRCUIT_BREAKER_DECLINE_LEVEL_MESSAGE:
            message_type_count[MARKET_WIDE_CIRCUIT_BREAKER_DECLINE_LEVEL_MESSAGE]++;
            //("MARKET_WIDE_CIRCUIT_BREAKER_DECLINE_LEVEL_MESSAGE\n");
            (*offset) += MARKET_WIDE_CIRCUIT_BREAKER_DECLINE_LEVEL_MESSAGE_SIZE;
            break;
        case MARKET_WIDE_CIRCUIT_BREAKER_STATUS_MESSAGE:
            message_type_count[MARKET_WIDE_CIRCUIT_BREAKER_STATUS_MESSAGE]++;
            //("MARKET_WIDE_CIRCUIT_BREAKER_STATUS_MESSAGE\n");
            (*offset) += MARKET_WIDE_CIRCUIT_BREAKER_STATUS_MESSAGE_SIZE;
            break;
        case QUOTING_PERIOD_UPDATE:
            message_type_count[QUOTING_PERIOD_UPDATE]++;
            //("QUOTING_PERIOD_UPDATE\n");
            (*offset) += QUOTING_PERIOD_UPDATE_SIZE;
            break;
        case LULD_AUCTION_COLLAR:
            message_type_count[LULD_AUCTION_COLLAR]++;
            //("LULD_AUCTION_COLLAR\n");
            (*offset) += LULD_AUCTION_COLLAR_SIZE;
            break;
        case OPERATIONAL_HALT:
            message_type_count[OPERATIONAL_HALT]++;
            //("OPERATIONAL_HALT\n");
            (*offset) += OPERATIONAL_HALT_SIZE;
            break;
        case ADD_ORDER_NO_MPID_ATTRIBUTION_MESSAGE:
            printf("add no mpid\n");
            message_type_count[ADD_ORDER_NO_MPID_ATTRIBUTION_MESSAGE]++;
            /*res = parse_header(buffer, len, offset, msg);
              offset+=ITCH_HEADER_SIZE;*/
            msg->Type = ADD_ORDER_NO_MPID_ATTRIBUTION_MESSAGE;
            res = parse_add_message(buffer, len, *offset, msg);
            (*offset) += ADD_ORDER_NO_MPID_SIZE;
            break;
        case ADD_ORDER_MPID_ATTRIBUTION_MESSAGE:
            printf("add mpid\n");
            message_type_count[ADD_ORDER_MPID_ATTRIBUTION_MESSAGE]++;
            /*res = parse_header(buffer, len, offset, msg);
              offset+=ITCH_HEADER_SIZE;*/
            msg->Type = ADD_ORDER_MPID_ATTRIBUTION_MESSAGE;
            res = parse_add_message(buffer, len, *offset, msg);
            msg->AddOrder.Attribution[0] = buffer[(*offset)+25];  
            msg->AddOrder.Attribution[1] = buffer[(*offset)+26];  
            msg->AddOrder.Attribution[2] = buffer[(*offset)+27];  
            msg->AddOrder.Attribution[3] = buffer[(*offset)+28];  
            (*offset) += ADD_ORDER_MPID_SIZE;
            break;
        case ADD_ORDER_ORDER_EXECUTED_MESSAGE:
            message_type_count[ADD_ORDER_ORDER_EXECUTED_MESSAGE]++;
            //("ADD_ORDER_ORDER_EXECUTED_MESSAGE\n");
            (*offset) += ADD_ORDER_ORDER_EXECUTED_MESSAGE_SIZE;
            break;
        case ADD_ORDER_ORDER_EXECUTED_WITH_PRICE_MESSAGE:
            message_type_count[ADD_ORDER_ORDER_EXECUTED_WITH_PRICE_MESSAGE]++;
            //("ADD_ORDER_ORDER_EXECUTED_WITH_PRICE_MESSAGE\n");
            (*offset) += ADD_ORDER_ORDER_EXECUTED_WITH_MESSAGE_SIZE;
            break;
        case ORDER_CANCEL_MESSAGE:
            message_type_count[ORDER_CANCEL_MESSAGE]++;
            //("ORDER_CANCEL_MESSAGE\n");
            (*offset) += ORDER_CANCEL_MESSAGE_SIZE;
            break;
        case ORDER_DELETE_MESSAGE:
            message_type_count[ORDER_DELETE_MESSAGE]++;
            //("ORDER_DELETE_MESSAGE\n");
            (*offset) += ORDER_DELETE_MESSAGE_SIZE;
            break;
        case ORDER_REPLACE_MESSAGE:
            message_type_count[ORDER_REPLACE_MESSAGE]++;
            //("ORDER_REPLACE_MESSAGE\n");
            (*offset) += ORDER_REPLACE_MESSAGE_SIZE;
            break;
        case TRADE_MESSAGE:
            message_type_count[TRADE_MESSAGE]++;
            //("TRADE_MESSAGE\n");
            (*offset) += TRADE_MESSAGE_SIZE;
            break;
        case CROSS_TRADE_MESSAGE:
            message_type_count[CROSS_TRADE_MESSAGE]++;
            //("CROSS_TRADE_MESSAGE\n");
            (*offset) += CROSS_TRADE_MESSAGE_SIZE;
            break;
        case BROKEN_TRADE_MESSAGE:
            message_type_count[BROKEN_TRADE_MESSAGE]++;
            //("BROKEN_TRADE_MESSAGE\n");
            (*offset) += BROKEN_TRADE_MESSAGE_SIZE;
            break;
        case NOII_MESSAGE:
            message_type_count[NOII_MESSAGE]++;
            //("NOII_MESSAGE\n");
            (*offset) += NOII_MESSAGE_SIZE;
            break;
        case RETAIL_INTEREST_MESSAGE:
            message_type_count[RETAIL_INTEREST_MESSAGE]++;
            //("RETAIL_INTEREST_MESSAGE\n");
            (*offset) += RETAIL_INTEREST_MESSAGE_SIZE;
            break;
        case DIRECT_LISTING_WITH_CAPITAL_RAISE_MESSAGE:
            message_type_count[DIRECT_LISTING_WITH_CAPITAL_RAISE_MESSAGE]++;
            //("DIRECT_LISTING_WITH_CAPITAL_RAISE_MESSAGE\n");
            (*offset) += DIRECT_LISTING_WITH_CAPITAL_RAISE_MESSAGE_SIZE;
            break;
        default:
            printf("default\n");
            (*offset) += msg->Length-ITCH_HEADER_SIZE+2;
    }
    return res;
}

u64 message_type_count[256];
