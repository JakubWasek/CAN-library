#ifndef CANLIB_CAN_CONFIG_HPP
#define CANLIB_CAN_CONFIG_HPP

#include <cstddef>
#include <cstdint>

namespace jw {

/** @brief Maximum payload length (DLC) in a classic CAN 2.0 frame. */
constexpr uint8_t max_dlc = 8U;

/** @brief Maximum 11-bit standard CAN 2.0A identifier (0x7FF). */
constexpr uint32_t max_std_id = 0x7FFU;

/** @brief Maximum 29-bit extended CAN 2.0B identifier (0x1FFFFFFF). */
constexpr uint32_t max_ext_id = 0x1FFFFFFFU;

/** @brief Maximum serialized frame size in bytes (4 B ID + 1 B type + 1 B DLC + 8 B data). */
constexpr std::size_t max_serialized_size = 14U;

/** @brief Supported CAN frame types identified polymorphically. */
enum class FrameType : uint8_t {
    DataStandard = 0U,  ///< Standard 11-bit CAN 2.0A data frame.
    DataExtended = 1U,  ///< Extended 29-bit CAN 2.0B data frame.
    Diagnostic = 2U,    ///< 29-bit diagnostic frame (OBD-II / UDS).
};

/** @brief Common diagnostic Service IDs (OBD-II / UDS). */
namespace diag_sid {
constexpr uint8_t obd = 0x01U;  ///< OBD-II Show Current Data.
constexpr uint8_t dtc = 0x03U;  ///< Read Diagnostic Trouble Codes.
constexpr uint8_t uds = 0x40U;  ///< Positive response SID offset.
}  // namespace diag_sid

/**
 * @brief Validates a standard 11-bit CAN identifier.
 * @param id Identifier to check.
 * @return true if id <= max_std_id.
 */
constexpr bool valid_std_ID(uint32_t id) {
    if (id <= max_std_id) {
        return true;
    }
    return false;
}

/**
 * @brief Validates an extended 29-bit CAN identifier.
 * @param id Identifier to check.
 * @return true if id <= max_ext_id.
 */
constexpr bool valid_ext_ID(uint32_t id) {
    if (id <= max_ext_id) {
        return true;
    }
    return false;
}

/**
 * @brief Validates CAN payload length (DLC).
 * @param dlc Length in bytes.
 * @return true if dlc <= max_dlc.
 */
constexpr bool valid_dlc(uint8_t dlc) {
    if (dlc <= max_dlc) {
        return true;
    }
    return false;
}

}  // namespace jw

#endif  // CANLIB_CAN_CONFIG_HPP
