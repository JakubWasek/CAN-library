#ifndef CANLIB_DIAGNOSTIC_CAN_MESSAGE_HPP
#define CANLIB_DIAGNOSTIC_CAN_MESSAGE_HPP

#include <cstdint>

#include "canlib/ExtendedDataCanMessage.hpp"

namespace jw {

class DiagnosticCanMessage : public ExtendedDataCanMessage {
public:

DiagnosticCanMessage(uint32_t id, uint8_t dlc, const std::array<uint8_t, max_dlc>& data): 
ExtendedDataCanMessage(id , dlc, data) {
if (dlc < 3U){
     throw std::invalid_argument("ERROR, (dlc < 3)");
    }
}

FrameType getType() const noexcept override {
    return FrameType::Diagnostic;
}

uint32_t geSID() const noexcept {
    return getData()[1];
}

uint32_t gePID() const noexcept {
    return getData()[2];
}

std::array<uint8_t, 5> getAnswer() const noexcept {
    return {getData()[3], getData()[4], getData()[5], getData()[6], getData()[7]};
}

protected:

private:

};

}  // namespace jw

#endif  // CANLIB_DIAGNOSTIC_CAN_MESSAGE_HPP

