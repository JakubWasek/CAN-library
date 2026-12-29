#ifndef CANLIB_I_CAN_TRANSCEIVER_HPP
#define CANLIB_I_CAN_TRANSCEIVER_HPP

#include <cstddef>

#include "canlib/CanMessage.hpp"
#include "canlib/ExtendedDataCanMessage.hpp"

namespace jw {

/**
 * @brief Abstract hardware abstraction interface (HAL) for CAN transceivers.
 */
class ICanTransceiver {
public:
    /**
     * @brief Receives the next frame from the transceiver buffer.
     * @param out_msg Destination object populated with the received frame.
     * @return true if a frame was received, false if the buffer is empty.
     */
    virtual bool receive(ExtendedDataCanMessage& out_msg) = 0;

    /**
     * @brief Transmits a CAN data frame onto the bus.
     * @param msg Frame to transmit (standard, extended, or diagnostic).
     * @return true if accepted/queued, false if rejected or buffer is full.
     */
    virtual bool send(const DataCanMessage& msg) = 0;

    /**
     * @brief Returns the number of frames currently waiting in the buffer.
     * @return Queued frame count.
     */
    virtual std::size_t buffer() const noexcept = 0;

    /** @brief Virtual destructor for safe polymorphic cleanup. */
    virtual ~ICanTransceiver() = default;
};

}  // namespace jw

#endif  // CANLIB_I_CAN_TRANSCEIVER_HPP
