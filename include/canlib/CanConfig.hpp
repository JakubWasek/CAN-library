#ifndef CANLIB_CAN_CONFIG_HPP
#define CANLIB_CAN_CONFIG_HPP

#include <cstddef>
#include <cstdint>

namespace jw {

constexpr uint8_t max_dlc = 8U;
constexpr uint32_t max_std_id = 0x7FFU;
constexpr uint32_t max_ext_id = 0x1FFFFFFFU;
constexpr std::size_t max_serialized_size = 14U;

enum class FrameType : uint8_t {

    DataStandard = 0U,
    DataExtended = 1U,
    Diagnostic = 2U,

};

namespace diag_sid {
   
    constexpr uint8_t obd = 0x01U;
    constexpr uint8_t dtc = 0x03U;
    constexpr uint8_t uds = 0x40U;

}

constexpr bool valid_std_ID(uint32_t id){
    if(id <= max_std_id){
        return true;
    }
    return false;
}

constexpr bool valid_ext_ID(uint32_t id){
    if(id <= max_ext_id){
        return true;
    }
    return false;
}

constexpr bool valid_dlc(uint8_t dlc){
    if(dlc <= max_dlc){
        return true;
    }
    return false;
}

}  // namespace jw

#endif  // CANLIB_CAN_CONFIG_HPP
