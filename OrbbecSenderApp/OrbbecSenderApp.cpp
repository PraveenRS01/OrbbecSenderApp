#include <cstdint>      // uint32_t, uint16_t, uint64_t
#include <memory>       // std::shared_ptr
#include <stdexcept>    // std::runtime_error
#include <iostream>

#include <winsock2.h>
#include <ws2tcpip.h>
#pragma comment(lib, "Ws2_32.lib")

#include <libobsensor/ObSensor.hpp>

#pragma pack(push, 1)

struct FrameHeader {
    uint32_t magic;
    uint16_t version;
    uint8_t  streamType;
    uint64_t timestamp;
    uint32_t width;
    uint32_t height;
    uint32_t bytesPerPixel;
    uint32_t payloadSize;
};

#pragma pack(pop)

static constexpr uint32_t FRAME_MAGIC = 0xDEADBEEF;
static constexpr uint16_t PROTOCOL_VERSION = 1;

SOCKET connectToServer(const char* ip, uint16_t port) {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET sock = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(port);
    inet_pton(AF_INET, ip, &addr.sin_addr);

    if (connect(sock, (sockaddr*)&addr, sizeof(addr)) != 0) {
        throw std::runtime_error("Failed to connect to PSI receiver");
    }

    return sock;
}

bool sendAll(SOCKET sock, const char* data, int length)
{
    int totalSent = 0;

    while (totalSent < length)
    {
        int sent = send(sock, data + totalSent, length - totalSent, 0);

        if (sent <= 0)
            return false;

        totalSent += sent;
    }

    return true;
}

int main() {
    try {
        // ---- TCP ----
        SOCKET sock = connectToServer("127.0.0.1", 9000);
        std::cout << "Connected to PSI receiver\n";

        // ---- ORBBEC ----
        ob::Context ctx;
        auto devices = ctx.queryDeviceList();
        if (devices->getCount() == 0) {
            throw std::runtime_error("No Orbbec devices found");
        }

        auto device = devices->getDevice(0);

        ob::Pipeline pipeline(device);
        auto config = std::make_shared<ob::Config>();

        // Get available color stream profiles
        auto profileList = pipeline.getStreamProfileList(OB_SENSOR_COLOR);
        if (!profileList || profileList->getCount() == 0) {
            throw std::runtime_error("No color stream profiles available");
        }

        // Pick the first available profile (safe default)
        std::shared_ptr<ob::VideoStreamProfile> profile = nullptr;

        for (int i = 0; i < profileList->getCount(); i++) {
            auto p = profileList->getProfile(i)->as<ob::VideoStreamProfile>();

            std::cout << "Checking profile: "
                << p->width() << "x" << p->height()
                << " format=" << p->format() << std::endl;

            if (p->format() == OB_FORMAT_RGB &&
                p->width() == 1280 &&
                p->height() == 720) {
                profile = p;
                break;
            }
        }

        if (!profile) {
            throw std::runtime_error("No RGB profile found!");
        }

        std::cout << "Using Color Profile: "
            << profile->width() << "x"
            << profile->height() << " @ "
            << profile->fps()
            << " format " << profile->format()
            << std::endl;

        std::cout << "Format: " << profile->format() << std::endl;

        // Enable stream using selected profile
        config->enableStream(profile);

        // Start pipeline WITHOUT callback
        pipeline.start(config);

        std::cout << "Orbbec RGB stream started\n";

        // ---- LOOP ----
        while (true) {
            auto frameset = pipeline.waitForFrames(1000);
            if (!frameset) {
                std::cout << "[WARN] No frameset received\n";
                continue;
            }

            std::cout << "[INFO] Frameset received\n";

            auto colorFrame = frameset->colorFrame();
            if (!colorFrame) {
                std::cout << "[WARN] No color frame\n";
                continue;
            }

            std::cout << "[INFO] Color frame OK\n";

            const uint8_t* data =
                reinterpret_cast<const uint8_t*>(colorFrame->data());

            uint32_t width = colorFrame->width();
            uint32_t height = colorFrame->height();
            uint32_t payloadSize = colorFrame->dataSize();
            uint32_t bpp = payloadSize / (width * height); // optional debug

            FrameHeader header{};
            header.magic = FRAME_MAGIC;
            header.version = PROTOCOL_VERSION;
            header.streamType = 0; // RGB
            header.timestamp = 0;
            header.width = width;
            header.height = height;
            header.bytesPerPixel = bpp;
            header.payloadSize = payloadSize;

            std::cout << "Data size: " << colorFrame->dataSize() << std::endl;
            std::cout << "Expected: " << width * height * 3 << std::endl;

            if (!sendAll(sock, reinterpret_cast<char*>(&header), sizeof(header)))
            {
                std::cerr << "Header send failed\n";
                break;
            }

            if (!sendAll(sock, reinterpret_cast<const char*>(data), payloadSize))
            {
                std::cerr << "Payload send failed\n";
                break;
            }

            std::cout << "Frame sent: "
                << width << "x" << height << std::endl;
        }

        closesocket(sock);
        WSACleanup();
    }
    catch (const std::exception& e) {
        std::cerr << "ERROR: " << e.what() << std::endl;
    }

    return 0;
}
