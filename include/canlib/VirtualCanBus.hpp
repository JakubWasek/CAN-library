#ifndef CANLIB_VIRTUAL_CAN_BUS_HPP
#define CANLIB_VIRTUAL_CAN_BUS_HPP

#include <array>
#include <cstddef>

#include "canlib/CanFilter.hpp"
#include "canlib/ExtendedDataCanMessage.hpp"
#include "canlib/ICanTransceiver.hpp"

namespace jw {

/**
 * @brief Fixed-capacity in-memory CAN bus simulator with filtering and priority arbitration.
 */
class VirtualCanBus : public ICanTransceiver {
public:
    /** @brief Default constructor creating an unfiltered virtual bus. */
    VirtualCanBus() = default;

    /**
     * @brief Constructor attaching an external CanFilter by pointer.
     * @param filter Filter evaluated on incoming frames (live updates supported).
     */
    VirtualCanBus(const CanFilter& filter) : m_filter(&filter) {}

    std::size_t buffer() const noexcept override;

    bool send(const DataCanMessage& msg) override;

    bool receive(ExtendedDataCanMessage& out_msg) override;

private:
    std::array<ExtendedDataCanMessage, 16> m_queue {};
    std::size_t m_count = 0;
    const CanFilter* m_filter = nullptr;
};

}  // namespace jw

#endif  // CANLIB_VIRTUAL_CAN_BUS_HPP
