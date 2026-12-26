#ifndef CANLIB_I_CAN_TRANSCEIVER_HPP
#define CANLIB_I_CAN_TRANSCEIVER_HPP

#include <cstddef>

#include "canlib/CanMessage.hpp"
#include "canlib/ExtendedDataCanMessage.hpp"

namespace jw {

class ICanTransceiver {
public:
virtual bool receive(ExtendedDataCanMessage& out_msg) = 0;
virtual bool send(const DataCanMessage& msg) = 0;
virtual std::size_t buffer() const noexcept = 0;

virtual ~ICanTransceiver() = default;

};

}  // namespace jw

#endif  // CANLIB_I_CAN_TRANSCEIVER_HPP
