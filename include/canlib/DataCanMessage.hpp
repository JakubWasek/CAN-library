#ifndef CANLIB_DATA_CAN_MESSAGE_HPP
#define CANLIB_DATA_CAN_MESSAGE_HPP

#include <array>
#include <cstddef>
#include <cstdint>
#include <initializer_list>

#include "canlib/CanMessage.hpp"

namespace jw {

/**
 * @brief Standard 11-bit CAN 2.0A data frame carrying up to 8 bytes (level 1).
 */
class DataCanMessage : public CanMessage {
public:
    /** @brief Default constructor creating an empty standard data frame. */
    DataCanMessage() = default;

    /**
     * @brief Parametric constructor for a standard 11-bit CAN data frame.
     * @param id 11-bit CAN identifier (0..0x7FF).
     * @param dlc Number of active data bytes (0..8).
     * @param data Fixed 8-byte payload array.
     * @throws std::invalid_argument If id > max_std_id or dlc > max_dlc.
     */
    DataCanMessage(uint32_t id, uint8_t dlc, const std::array<uint8_t, max_dlc>& data)
        : CanMessage(id, dlc, max_std_id), m_data(data) {}

    bool isExtended() const noexcept override;

    FrameType getType() const noexcept override;

    std::size_t serialize(uint8_t* buffer, std::size_t buffer_size) const override;

    /**
     * @brief Returns a read-only reference to the 8-byte payload array.
     * @return Constant reference to the payload.
     */
    constexpr const std::array<uint8_t, max_dlc>& getData() const noexcept {
        return m_data;
    }

    /**
     * @brief Compares two data frames including their payload bytes.
     * @param other Data frame to compare against.
     * @return true if header and payload match.
     */
    bool operator==(const DataCanMessage& other) const noexcept;

    /**
     * @brief Checks inequality between two data frames.
     * @param other Data frame to compare against.
     * @return true if frames differ.
     */
    bool operator!=(const DataCanMessage& other) const noexcept;

    /**
     * @brief Provides checked read/write access to a payload byte.
     * @param index Byte index (0..dlc-1).
     * @return Reference to the payload byte.
     * @throws std::invalid_argument If index >= getDLC().
     */
    uint8_t& operator[](std::size_t index);

protected:
    uint8_t m_id_size = 2U;

    /**
     * @brief Protected constructor allowing derived classes to pass a custom ID limit.
     * @param id Frame identifier.
     * @param dlc Number of active data bytes (0..8).
     * @param max_allowed_id Upper ID bound (e.g., max_ext_id).
     * @param data Fixed 8-byte payload array.
     */
    DataCanMessage(uint32_t id,
                   uint8_t dlc,
                   uint32_t max_allowed_id,
                   const std::array<uint8_t, max_dlc>& data)
        : CanMessage(id, dlc, max_allowed_id), m_data(data) {}

private:
    std::array<uint8_t, max_dlc> m_data {};
};

}  // namespace jw

#endif  // CANLIB_DATA_CAN_MESSAGE_HPP
