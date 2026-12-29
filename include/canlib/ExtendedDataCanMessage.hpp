#ifndef CANLIB_EXTENDED_DATA_CAN_MESSAGE_HPP
#define CANLIB_EXTENDED_DATA_CAN_MESSAGE_HPP

#include <cstdint>
#include <initializer_list>

#include "canlib/DataCanMessage.hpp"

namespace jw {

/**
 * @brief Extended 29-bit CAN 2.0B data frame with J1939 ID field helpers (level 2).
 */
class ExtendedDataCanMessage : public DataCanMessage {
public:
    /** @brief Default constructor creating an empty extended 29-bit frame. */
    ExtendedDataCanMessage() : DataCanMessage(0U, 0U, max_ext_id, {}) {
        m_id_size = 4U;
    }

    /**
     * @brief Parametric constructor for an extended 29-bit CAN data frame.
     * @param id 29-bit CAN identifier (0..0x1FFFFFFF).
     * @param dlc Number of active data bytes (0..8).
     * @param data Fixed 8-byte payload array.
     * @throws std::invalid_argument If id > max_ext_id or dlc > max_dlc.
     */
    ExtendedDataCanMessage(uint32_t id, uint8_t dlc, const std::array<uint8_t, max_dlc>& data)
        : DataCanMessage(id, dlc, max_ext_id, data) {
        m_id_size = 4U;
    }

    bool isExtended() const noexcept override;

    FrameType getType() const noexcept override;

    /**
     * @brief Extracts the 3-bit priority field from bits 28..26 of the 29-bit ID.
     * @return Priority value (0..7, 0 = highest).
     */
    uint32_t getPriority() const noexcept;

    /**
     * @brief Extracts the 8-bit source address from bits 7..0 of the 29-bit ID.
     * @return Source address (0x00..0xFF).
     */
    uint32_t getAddr() const noexcept;

    /**
     * @brief Extracts the 18-bit Parameter Group Number (PGN) from bits 25..8.
     * @return 18-bit PGN value.
     */
    uint32_t getPgn() const noexcept;

protected:

private:
};

}  // namespace jw

#endif  // CANLIB_EXTENDED_DATA_CAN_MESSAGE_HPP
