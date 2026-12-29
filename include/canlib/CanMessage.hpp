#ifndef CANLIB_CAN_MESSAGE_HPP
#define CANLIB_CAN_MESSAGE_HPP

#include <cstddef>
#include <cstdint>
#include <stdexcept>

#include "canlib/CanConfig.hpp"

namespace jw {

/**
 * @brief Abstract base class representing a generic CAN frame (level 0).
 */
class CanMessage {
public:
    /**
     * @brief Returns the CAN identifier.
     * @return 11-bit or 29-bit frame ID.
     */
    constexpr uint32_t getID() const noexcept {
        return m_id;
    }

    /**
     * @brief Returns the Data Length Code (DLC).
     * @return Number of active payload bytes (0..8).
     */
    constexpr uint8_t getDLC() const noexcept {
        return m_dlc;
    }

    /**
     * @brief Sets the frame identifier with range validation.
     * @param id New CAN identifier.
     * @throws std::invalid_argument If id exceeds the allowed limit.
     */
    void setID(uint32_t id);

    /**
     * @brief Sets the payload length (DLC) with range validation.
     * @param dlc New DLC value (0..8).
     * @throws std::invalid_argument If dlc > max_dlc.
     */
    void setDLC(uint8_t dlc);

    /**
     * @brief Compares CAN arbitration priority (lower ID has higher priority).
     * @param other Frame to compare against.
     * @return true if this frame has lower ID than other.
     */
    bool operator<(const CanMessage& other) const noexcept;

    /**
     * @brief Compares frame headers (ID, DLC, extended flag, and type).
     * @param other Frame to compare against.
     * @return true if frame headers match.
     */
    bool operator==(const CanMessage& other) const noexcept;

    /**
     * @brief Checks inequality between two frames.
     * @param other Frame to compare against.
     * @return true if frames differ.
     */
    bool operator!=(const CanMessage& other) const noexcept;

    /**
     * @brief Indicates whether the frame uses a 29-bit extended ID.
     * @return true for CAN 2.0B (29-bit), false for CAN 2.0A (11-bit).
     */
    virtual bool isExtended() const noexcept = 0;

    /**
     * @brief Returns the concrete polymorphic frame type.
     * @return FrameType enum value.
     */
    virtual FrameType getType() const noexcept = 0;

    /**
     * @brief Serializes the frame into a raw byte buffer (Big-Endian ID).
     * @param buffer Destination byte buffer.
     * @param buffer_size Capacity of the destination buffer in bytes.
     * @return Number of bytes written.
     * @throws std::invalid_argument If buffer is nullptr.
     * @throws std::out_of_range If buffer_size is too small.
     */
    virtual std::size_t serialize(uint8_t* buffer, std::size_t buffer_size) const = 0;

    /** @brief Virtual destructor for safe polymorphic deletion. */
    virtual ~CanMessage() = default;

protected:
    /** @brief Default constructor for derived classes. */
    CanMessage() = default;

    /**
     * @brief Parametric constructor validating ID and DLC bounds.
     * @param i Frame identifier.
     * @param d Payload length (DLC).
     * @param mi Maximum allowed identifier for the concrete frame type.
     * @throws std::invalid_argument If ID or DLC is out of range.
     */
    CanMessage(uint32_t i, uint8_t d, uint32_t mi) : m_id(i), m_dlc(d), m_max_allowed_id(mi) {
        if (m_dlc > max_dlc) {
            throw std::invalid_argument("ERROR (dlc > max_dlc)");
        }
        if (m_id > m_max_allowed_id) {
            throw std::invalid_argument("ERROR (id > max_id)");
        }
    }

private:
    uint32_t m_id {};
    uint8_t m_dlc {};
    uint32_t m_max_allowed_id {max_std_id};
};

}  // namespace jw

#endif  // CANLIB_CAN_MESSAGE_HPP
