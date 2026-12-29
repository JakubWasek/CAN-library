#include <algorithm>
#include <array>
#include <iomanip>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <vector>

#include "canlib/CanFilter.hpp"
#include "canlib/DataCanMessage.hpp"
#include "canlib/DiagnosticCanMessage.hpp"
#include "canlib/ExtendedDataCanMessage.hpp"
#include "canlib/VirtualCanBus.hpp"

namespace {

const char* frameTypeName(jw::FrameType type) {
    switch (type) {
        case jw::FrameType::DataStandard:
            return "DataStandard";
        case jw::FrameType::DataExtended:
            return "DataExtended";
        case jw::FrameType::Diagnostic:
            return "Diagnostic";
    }
    return "Unknown";
}

std::ostream& operator<<(std::ostream& os, jw::FrameType type) {
    return os << frameTypeName(type);
}

void clearInput() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

bool readHexUint32(const char* prompt, uint32_t& out_value) {
    std::cout << prompt;
    if (!(std::cin >> std::hex >> out_value)) {
        std::cout << std::dec;
        clearInput();
        std::cout << "  Invalid hexadecimal input.\n";
        return false;
    }
    std::cout << std::dec;
    return true;
}

bool readDecUint32(const char* prompt, uint32_t& out_value) {
    std::cout << prompt;
    if (!(std::cin >> std::dec >> out_value)) {
        clearInput();
        std::cout << "  Invalid number input.\n";
        return false;
    }
    return true;
}

bool readPayloadBytes(uint8_t dlc, std::array<uint8_t, jw::max_dlc>& out_data) {
    out_data.fill(0U);
    const uint8_t count = std::min<uint8_t>(dlc, jw::max_dlc);
    if (count == 0U) {
        return true;
    }

    std::cout << "  Enter " << static_cast<int>(count)
              << " data byte(s) in HEX (separated by spaces, e.g. 11 22 AA): ";
    for (uint8_t i = 0U; i < count; ++i) {
        unsigned int byte_val = 0U;
        if (!(std::cin >> std::hex >> byte_val) || byte_val > 0xFFU) {
            std::cout << std::dec;
            clearInput();
            std::cout << "  Invalid byte value (expected 00..FF).\n";
            return false;
        }
        out_data[i] = static_cast<uint8_t>(byte_val);
    }
    std::cout << std::dec;
    return true;
}

void printHexBytes(const uint8_t* data, std::size_t length) {
    for (std::size_t i = 0; i < length; ++i) {
        std::cout << std::hex << std::uppercase << std::setw(2) << std::setfill('0')
                  << static_cast<int>(data[i]);
        if (i + 1 < length) {
            std::cout << ' ';
        }
    }
    std::cout << std::dec << std::setfill(' ');
}

void printFramePolymorphic(const jw::CanMessage& msg) {
    std::array<uint8_t, jw::max_serialized_size> raw {};
    const std::size_t bytes_written = msg.serialize(raw.data(), raw.size());

    std::cout << "  ID=0x" << std::hex << std::uppercase << msg.getID() << std::dec
              << " | DLC=" << static_cast<int>(msg.getDLC())
              << " | Ext=" << (msg.isExtended() ? "YES" : "NO")
              << " | Type=" << msg.getType()
              << " | Serialized (" << bytes_written << " B): [";
    printHexBytes(raw.data(), bytes_written);
    std::cout << "]\n";
}

void runAutomaticDemo() {
    std::cout << "\n==============================================\n";
    std::cout << "   CAN Library (namespace jw) - AUTO DEMO     \n";
    std::cout << "==============================================\n\n";

    std::cout << "[1] 3 inheritance levels, polymorphism, and serialization:\n";
    jw::DataCanMessage stdFrame(
        0x123U, 4U, {0x11U, 0x22U, 0x33U, 0x44U, 0U, 0U, 0U, 0U});
    jw::ExtendedDataCanMessage extFrame(
        0x18FEF100U, 3U, {0xAAU, 0xBBU, 0xCCU, 0U, 0U, 0U, 0U, 0U});
    jw::DiagnosticCanMessage diagFrame(
        0x18DA10F1U, 5U, {0x02U, jw::diag_sid::obd, 0x0CU, 0x1AU, 0xF8U, 0U, 0U, 0U});

    std::vector<const jw::CanMessage*> frames = {&stdFrame, &extFrame, &diagFrame};
    for (const jw::CanMessage* frame : frames) {
        printFramePolymorphic(*frame);
    }

    std::cout << "\n[2] Extended (29-bit) and diagnostic fields:\n";
    std::cout << "  Extended ID=0x" << std::hex << std::uppercase << extFrame.getID() << std::dec
              << " -> Priority=" << extFrame.getPriority()
              << ", PGN=0x" << std::hex << extFrame.getPgn()
              << ", SourceAddr=0x" << extFrame.getAddr() << std::dec << '\n';

    const auto ans = diagFrame.getAnswer();
    std::cout << "  Diagnostic -> SID=0x" << std::hex << std::uppercase << diagFrame.geSID()
              << ", PID=0x" << diagFrame.gePID() << std::dec
              << ", Answer[3..7]=[";
    printHexBytes(ans.data(), ans.size());
    std::cout << "]\n";

    std::cout << "\n[3] Operators (<, ==, !=, []):\n";
    jw::DataCanMessage stdCopy = stdFrame;
    std::cout << "  stdFrame == stdCopy: " << (stdFrame == stdCopy ? "YES" : "NO") << '\n';
    stdFrame[0] = 0xFFU;
    std::cout << "  After stdFrame[0] = 0xFF -> byte[0]=0x" << std::hex << std::uppercase
              << static_cast<int>(stdFrame[0]) << std::dec
              << ", stdFrame != stdCopy: " << (stdFrame != stdCopy ? "YES" : "NO") << '\n';

    jw::DataCanMessage urgentAbs(
        0x080U, 2U, {0x01U, 0x02U, 0U, 0U, 0U, 0U, 0U, 0U});
    std::cout << "  Arbitration (0x080 < 0x123): " << (urgentAbs < stdFrame ? "YES" : "NO") << '\n';

    std::cout << "\n[4] Exception handling:\n";
    try {
        jw::DataCanMessage badId(0x999U, 1U, {0x01U, 0U, 0U, 0U, 0U, 0U, 0U, 0U});
        (void)badId;
    } catch (const std::invalid_argument& ex) {
        std::cout << "  [OK] Caught invalid 11-bit ID: " << ex.what() << '\n';
    }

    try {
        jw::DiagnosticCanMessage badDiag(0x18DA10F1U, 2U, {0x01U, 0x01U, 0U, 0U, 0U, 0U, 0U, 0U});
        (void)badDiag;
    } catch (const std::invalid_argument& ex) {
        std::cout << "  [OK] Caught too small diagnostic DLC: " << ex.what() << '\n';
    }

    try {
        (void)stdFrame[7];
    } catch (const std::exception& ex) {
        std::cout << "  [OK] Caught out-of-range []: " << ex.what() << '\n';
    }

    try {
        std::array<uint8_t, 4> tinyBuf {};
        (void)extFrame.serialize(tinyBuf.data(), tinyBuf.size());
    } catch (const std::out_of_range& ex) {
        std::cout << "  [OK] Caught too small serialize() buffer: " << ex.what() << '\n';
    }

    std::cout << "\n[5] VirtualCanBus - out-of-order transmission and arbitration:\n";
    jw::VirtualCanBus bus;
    bus.send(extFrame);
    bus.send(diagFrame);
    bus.send(stdFrame);
    bus.send(urgentAbs);

    std::cout << "  Frames queued in buffer: " << bus.buffer() << '\n';
    std::cout << "  Receiving in CAN priority order (ascending ID):\n";

    jw::ExtendedDataCanMessage rx;
    while (bus.receive(rx)) {
        std::cout << "    Received ID=0x" << std::hex << std::uppercase << rx.getID() << std::dec
                  << " | DLC=" << static_cast<int>(rx.getDLC())
                  << " | Data=[";
        printHexBytes(rx.getData().data(), rx.getDLC());
        std::cout << "]\n";
    }

    std::cout << "\n[6] CanFilter (bitmask + live switch to 29-bit mode):\n";
    jw::CanFilter filter(false, 0x7F0U, 0x120U);
    jw::VirtualCanBus filteredBus(filter);

    std::cout << "  11-bit filter (0x120..0x12F):\n";
    std::cout << "    send(0x123): " << (filteredBus.send(stdFrame) ? "ACCEPTED" : "REJECTED") << '\n';
    std::cout << "    send(0x080): " << (filteredBus.send(urgentAbs) ? "ACCEPTED" : "REJECTED") << '\n';

    filter.setExtended_only(true);
    filter.setMask(0x1FFF00FFU);
    filter.setFilter(0x18DA00F1U);

    std::cout << "  After live filter update (29-bit only, 0x18DA__F1):\n";
    std::cout << "    send(0x123 std):       "
              << (filteredBus.send(stdFrame) ? "ACCEPTED" : "REJECTED") << '\n';
    std::cout << "    send(0x18FEF100 ext):  "
              << (filteredBus.send(extFrame) ? "ACCEPTED" : "REJECTED") << '\n';
    std::cout << "    send(0x18DA10F1 diag): "
              << (filteredBus.send(diagFrame) ? "ACCEPTED" : "REJECTED") << '\n';
    std::cout << "  Frames queued after filtering: " << filteredBus.buffer() << '\n';
}

void printMenu(const jw::VirtualCanBus& bus, const jw::CanFilter& filter) {
    std::cout << "\n==============================================\n";
    std::cout << "      CAN Library Interactive Demo (jw)       \n";
    std::cout << "----------------------------------------------\n";
    std::cout << "  Bus queue: " << bus.buffer() << "/16"
              << " | Filter: " << (filter.getExtended_only() ? "29-bit only" : "All")
              << ", Mask=0x" << std::hex << std::uppercase << filter.getMask()
              << ", ID=0x" << filter.getFilter() << std::dec << '\n';
    std::cout << "----------------------------------------------\n";
    std::cout << "  1. Run automatic showcase (all 6 tests)\n";
    std::cout << "  2. Send Standard CAN frame (11-bit)\n";
    std::cout << "  3. Send Extended CAN frame (29-bit)\n";
    std::cout << "  4. Send Diagnostic CAN frame (OBD-II / UDS)\n";
    std::cout << "  5. Configure CanFilter\n";
    std::cout << "  6. Receive next frame (CAN arbitration)\n";
    std::cout << "  0. Exit\n";
    std::cout << "==============================================\n";
}

}  // namespace

int main() {
    jw::CanFilter liveFilter;
    jw::VirtualCanBus liveBus(liveFilter);

    bool running = true;
    while (running) {
        printMenu(liveBus, liveFilter);

        uint32_t choice = 0U;
        if (!readDecUint32("Select option: ", choice)) {
            if (std::cin.eof()) {
                break;
            }
            continue;
        }

        try {
            if (choice == 0U) {
                running = false;
                std::cout << "Goodbye!\n";
            } else if (choice == 1U) {
                runAutomaticDemo();
            } else if (choice == 2U) {
                uint32_t id = 0U;
                uint32_t dlc = 0U;
                std::array<uint8_t, jw::max_dlc> data {};
                if (!readHexUint32("  Enter 11-bit ID (HEX, 0..7FF): ", id)) continue;
                if (!readDecUint32("  Enter DLC (0..8): ", dlc)) continue;
                if (!readPayloadBytes(static_cast<uint8_t>(dlc), data)) continue;

                jw::DataCanMessage msg(id, static_cast<uint8_t>(dlc), data);
                printFramePolymorphic(msg);
                const bool ok = liveBus.send(msg);
                std::cout << "  Bus transmit: " << (ok ? "ACCEPTED" : "REJECTED (filter/full)") << '\n';
            } else if (choice == 3U) {
                uint32_t id = 0U;
                uint32_t dlc = 0U;
                std::array<uint8_t, jw::max_dlc> data {};
                if (!readHexUint32("  Enter 29-bit ID (HEX, 0..1FFFFFFF): ", id)) continue;
                if (!readDecUint32("  Enter DLC (0..8): ", dlc)) continue;
                if (!readPayloadBytes(static_cast<uint8_t>(dlc), data)) continue;

                jw::ExtendedDataCanMessage msg(id, static_cast<uint8_t>(dlc), data);
                printFramePolymorphic(msg);
                std::cout << "  J1939 fields -> Priority=" << msg.getPriority()
                          << ", PGN=0x" << std::hex << std::uppercase << msg.getPgn()
                          << ", SourceAddr=0x" << msg.getAddr() << std::dec << '\n';
                const bool ok = liveBus.send(msg);
                std::cout << "  Bus transmit: " << (ok ? "ACCEPTED" : "REJECTED (filter/full)") << '\n';
            } else if (choice == 4U) {
                uint32_t id = 0U;
                uint32_t dlc = 0U;
                std::array<uint8_t, jw::max_dlc> data {};
                if (!readHexUint32("  Enter 29-bit Diagnostic ID (HEX, e.g. 18DA10F1): ", id)) continue;
                if (!readDecUint32("  Enter DLC (3..8): ", dlc)) continue;
                if (!readPayloadBytes(static_cast<uint8_t>(dlc), data)) continue;

                jw::DiagnosticCanMessage msg(id, static_cast<uint8_t>(dlc), data);
                printFramePolymorphic(msg);
                const auto ans = msg.getAnswer();
                std::cout << "  Diagnostic -> SID=0x" << std::hex << std::uppercase << msg.geSID()
                          << ", PID=0x" << msg.gePID() << std::dec << ", Answer=[";
                printHexBytes(ans.data(), ans.size());
                std::cout << "]\n";
                const bool ok = liveBus.send(msg);
                std::cout << "  Bus transmit: " << (ok ? "ACCEPTED" : "REJECTED (filter/full)") << '\n';
            } else if (choice == 5U) {
                uint32_t ext_mode = 0U;
                uint32_t mask = 0U;
                uint32_t filter_id = 0U;
                if (!readDecUint32("  Extended frames only? (0 = No, 1 = Yes): ", ext_mode)) continue;
                if (!readHexUint32("  Enter Mask (HEX, 0 = accept all): ", mask)) continue;
                if (!readHexUint32("  Enter Filter ID (HEX): ", filter_id)) continue;

                liveFilter.setExtended_only(ext_mode != 0U);
                liveFilter.setMask(mask);
                liveFilter.setFilter(filter_id);
                std::cout << "  Filter updated (active immediately on VirtualCanBus).\n";
            } else if (choice == 6U) {
                jw::ExtendedDataCanMessage rx;
                if (liveBus.receive(rx)) {
                    std::cout << "  Received highest-priority frame:\n";
                    printFramePolymorphic(rx);
                } else {
                    std::cout << "  Bus buffer is empty.\n";
                }
            } else {
                std::cout << "  Unknown option. Please select 0..6.\n";
            }
        } catch (const std::exception& ex) {
            std::cout << "  [EXCEPTION CAUGHT] " << ex.what() << '\n';
        }
    }

    return 0;
}
