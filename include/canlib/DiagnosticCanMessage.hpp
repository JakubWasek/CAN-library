#ifndef CANLIB_DIAGNOSTIC_CAN_MESSAGE_HPP
#define CANLIB_DIAGNOSTIC_CAN_MESSAGE_HPP

#include <cstdint>

#include "canlib/ExtendedDataCanMessage.hpp"

namespace jw {

/**
 * @brief Diagnostic OBD-II / UDS CAN frame based on 29-bit CAN 2.0B (level 3).
 *
 * Payload layout: [0] length, [1] SID, [2] PID, [3..7] response data bytes.
 */
class DiagnosticCanMessage : public ExtendedDataCanMessage {
public:
    /** @brief Default constructor creating an empty diagnostic frame. */
    DiagnosticCanMessage() = default;

    /**
     * @brief Parametric constructor validating minimum diagnostic DLC (>= 3).
     * @param id 29-bit diagnostic CAN identifier.
     * @param dlc Payload length (must be in range 3..8).
     * @param data Fixed 8-byte payload array.
     * @throws std::invalid_argument If id > max_ext_id, dlc < 3, or dlc > max_dlc.
     */
    DiagnosticCanMessage(uint32_t id, uint8_t dlc, const std::array<uint8_t, max_dlc>& data)
        : ExtendedDataCanMessage(id, dlc, data) {
        if (dlc < 3U) {
            throw std::invalid_argument("ERROR, (dlc < 3)");
        }
    }

    FrameType getType() const noexcept override;

    /**
     * @brief Returns the diagnostic Service ID (payload byte 1).
     * @return Service ID (SID).
     */
    uint32_t geSID() const noexcept;

    /**
     * @brief Returns the diagnostic Parameter ID (payload byte 2).
     * @return Parameter ID (PID).
     */
    uint32_t gePID() const noexcept;

    /**
     * @brief Returns the 5 diagnostic response bytes (payload bytes 3..7).
     * @return 5-byte array containing the response payload.
     */
    std::array<uint8_t, 5> getAnswer() const noexcept;

protected:

private:
};

}  // namespace jw

#endif  // CANLIB_DIAGNOSTIC_CAN_MESSAGE_HPP
