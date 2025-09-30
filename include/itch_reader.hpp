#ifndef ORDER_BOOK_ITCH_READER_HPP
#define ORDER_BOOK_ITCH_READER_HPP

#include "itch_common.hpp"
#include <cstdint>
#include <cstddef>
#include "cpu_affinity.hpp"  // ← ADD THIS LINE


namespace ITCH {

// Reads Nasdaq BinaryFILE and retrieves message data segments
class Reader {
public:
    // Delete the default constructor when there is no file needed. 
    Reader()                                            = delete;   // must provide filename

    Reader(char const * _filename);
    Reader(char const * _filename, size_t _bufferSize);

    // Our Reader also take cpu constructor as parameter. 

    Reader(char const * _filename, size_t _bufferSize, int cpu_core);  


    Reader(const Reader& p)                             = delete;
    Reader& operator=(const Reader& p)                  = delete;

    ~Reader();

    char const * nextMessage();
    long long getTotalBytesRead() const;

    bool setAffinity(int cpu_core);  
    bool isAffinityEnabled() const { return affinity_manager_.isAffinityEnabled(); } 


private:
// const are declared before any other variables. 
// This declaration should be in the order of constructor. 
    int const       fdItch;
    size_t const    bufferSize;
    char * const    buffer;
    char *          _buffer;
    size_t          validBytes;
    long long       totalBytesRead;
    Trading::CPUAffinityManager affinity_manager_;

};

namespace Parser {
    SystemEventMessage                  createSystemEventMessage(char const * data);
    StockDirectoryMessage               createStockDirectoryMessage(char const *);
    StockTradingActionMessage           createStockTradingActionMessage(char const *);
    RegSHORestrictionMessage            createRegSHORestrictionMessage(char const *);
    MarketParticipantPositionMessage    createMarketParticipantPositionMessage(char const *);
    MWCBDeclineLevelMessage             createMWCBDeclineLevelMessage(char const *);
    MWCBStatusMessage                   createMWCBStatusMessage(char const *);
    IPOQuotingPeriodUpdateMessage       createIPOQuotingPeriodUpdateMessage(char const *);
    LULDAuctionCollarMessage            createLULDAuctionCollarMessage(char const *);
    OperationalHaltMessage              createOperationalHaltMessage(char const *);
    AddOrderMessage                     createAddOrderMessage(char const *);
    AddOrderMPIDAttributionMessage      createAddOrderMPIDAttributionMessage(char const *);
    OrderExecutedMessage                createOrderExecutedMessage(char const *);
    OrderExecutedWithPriceMessage       createOrderExecutedWithPriceMessage(char const *);
    OrderCancelMessage                  createOrderCancelMessage(char const *);
    OrderDeleteMessage                  createOrderDeleteMessage(char const *);
    OrderReplaceMessage                 createOrderReplaceMessage(char const *);
    TradeMessage                        createTradeMessage(char const *);
    CrossTradeMessage                   createCrossTradeMessage(char const *);
    BrokenTradeMessage                  createBrokenTradeMessage(char const *);
    NOIIMessage                         createNOIIMessage(char const *);
    RetailInterestMessage               createRetailInterestMessage(char const *);
    DirectListingWithCapitalRaisePriceDiscoveryMessage createDirectListingWithCapitalRaisePriceDiscoveryMessage(char const *);

    MessageType_t getDataMessageType(char const *);
    Timestamp_t getDataTimestamp(char const *);
    Timestamp_t strToTimestamp(char const *);
};

} // namespace ITCH

#endif // ORDER_BOOK_ITCH_READER_HPP