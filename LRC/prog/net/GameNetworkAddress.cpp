#include "GameNetworkSocket.h"
#include <cstdlib>
#include <cstdio>
#include <cstring>

namespace lrc::game {
namespace {
//007bfb50/007bfa20 are direct zeroed HeapAlloc/HeapFree wrappers using
//009ba670. They are separate from all Engine IMemAlloc pools.
void* zeroedCrtAllocation(std::uint32_t bytes) {
    return ::HeapAlloc(GameNetworkSocketServices::Required().crtHeap, HEAP_ZERO_MEMORY, bytes ? bytes : 16);
}
void releaseCrtAllocation(void* block) {
    if (block) ::HeapFree(GameNetworkSocketServices::Required().crtHeap, 0, block);
}
char* duplicateCrtString(const char* source) {
    if (!source) return nullptr;
    const auto bytes = static_cast<std::uint32_t>(std::strlen(source) + 1);
    auto* copy = static_cast<char*>(zeroedCrtAllocation(bytes));
    if (copy) std::memcpy(copy, source, bytes);
    return copy;
}
void WSAAPI fallbackFreeAddressInfo(addrinfo* entry) { //00597640,RET4
    while (entry) {
        releaseCrtAllocation(entry->ai_canonname); releaseCrtAllocation(entry->ai_addr);
        auto* next = entry->ai_next; releaseCrtAllocation(entry); entry = next;
    }
}
addrinfo* createIPv4Entry(std::uint32_t address, std::uint16_t port,
                        std::int32_t type, std::int32_t protocol) {
    auto* entry = static_cast<addrinfo*>(zeroedCrtAllocation(0x20));
    if (!entry) return nullptr;
    auto* socketAddress = static_cast<sockaddr_in*>(zeroedCrtAllocation(0x10));
    if (!socketAddress) { releaseCrtAllocation(entry); return nullptr; }
    socketAddress->sin_family = AF_INET; socketAddress->sin_port = port; socketAddress->sin_addr.s_addr = address;
    entry->ai_family = AF_INET; entry->ai_socktype = type; entry->ai_protocol = protocol;
    entry->ai_addrlen = 0x10; entry->ai_addr = reinterpret_cast<sockaddr*>(socketAddress); return entry;
}
int mappedHostError(int error) { return error == 0x2afa || error == 0x2afb ? error : 0x2af9; }
int WSAAPI fallbackGetAddressInfo(const char* node, const char* service,
                                 const addrinfo* hints, addrinfo** result) { //00597690,651instructions,RET10
    *result = nullptr;
    if (!node && !service) return 0x2af9;
    std::uint32_t flags = 0;
    std::int32_t type = 0, protocol = 0;
    if (hints) {
        if (hints->ai_addrlen || hints->ai_canonname || hints->ai_addr || hints->ai_next) return 0x2afb;
        flags = hints->ai_flags;
        if ((flags & 2u) && !node) return 0x2726;
        if (hints->ai_family && hints->ai_family != AF_INET) return 0x273f;
        type = hints->ai_socktype;
        if (type && type != SOCK_STREAM && type != SOCK_DGRAM && type != SOCK_RAW) return 0x273c;
        protocol = hints->ai_protocol;
    }
    std::uint16_t port = 0, datagramPort = 0;
    bool addDatagram = false;
    if (service) {
        char* end;
        port = static_cast<std::uint16_t>(std::strtoul(service, &end, 10));
        if (!*end) {
            port = ::htons(port); datagramPort = port;
            if (!type) { type = SOCK_STREAM; addDatagram = true; }
        } else {
            std::uint16_t streamPort = 0;
            if (!type || type == SOCK_DGRAM) {
                if (auto* entry = ::getservbyname(service, "udp")) port = datagramPort = static_cast<std::uint16_t>(entry->s_port);
            }
            if (!type || type == SOCK_STREAM) {
                if (auto* entry = ::getservbyname(service, "tcp")) port = streamPort = static_cast<std::uint16_t>(entry->s_port);
            }
            if (!port) return type ? 0x277d : 0x2af9;
            if (!type) {
                type = streamPort ? SOCK_STREAM : SOCK_DGRAM;
                addDatagram = streamPort && datagramPort;
            }
        }
    }
    int error = 0;
    std::uint32_t numericAddress = 0;
    bool numeric = !node;
    if (node) {
        unsigned dots = 0;
        for (auto* cursor = node; *cursor; ++cursor) if (*cursor == '.') ++dots;
        if (dots == 3) { numericAddress = ::inet_addr(node); numeric = numericAddress != INADDR_NONE; }
        if (!numeric) {
            if (flags & 4u) return 0x2af9;
            char first[1025]{}, second[1025]{}; //readonly zero blocks00900ce0/00901100
            std::strncpy(first, node, 0x400); first[0x400] = 0;
            char* previous = first; char* canonical = second;
            unsigned aliases = 0;
            for (;;) {
                *result = nullptr; *canonical = 0;
                auto* host = ::gethostbyname(node); //native retries the same node; buffers only detect alias repetition
                if (!host) error = mappedHostError(::WSAGetLastError());
                else {
                    if (host->h_addrtype == AF_INET && host->h_length == 4) {
                        auto** link = result;
                        for (auto** address = host->h_addr_list; *address; ++address) {
                            std::uint32_t word; std::memcpy(&word, *address, 4);
                            *link = createIPv4Entry(word, port, type, protocol);
                            if (!*link) { error = 0x2747; break; }
                            link = &(*link)->ai_next;
                        }
                    }
                    if (!error) { std::strncpy(canonical, host->h_name, 0x400); canonical[0x400] = 0; }
                }
                if (error) break;
                if (*result) {
                    if (flags & 2u) {
                        (*result)->ai_canonname = duplicateCrtString(canonical);
                        if (!(*result)->ai_canonname) error = 0x2747;
                    }
                    break;
                }
                if (!*canonical || !std::strcmp(previous, canonical) || ++aliases == 16) { error = 0x2afb; break; }
                auto* swap = previous; previous = canonical; canonical = swap;
            }
        }
    }
    if (numeric) {
        if (!node) numericAddress = ::htonl(flags & 1u ? 0u : 0x7f000001u);
        *result = createIPv4Entry(numericAddress, port, type, protocol);
        if (!*result) error = 0x2747;
        else if (node) {
            (*result)->ai_flags |= 4;
            if (flags & 2u) {
                in_addr address; address.s_addr = numericAddress;
                (*result)->ai_canonname = duplicateCrtString(::inet_ntoa(address));
                if (!(*result)->ai_canonname) error = 0x2747;
            }
        }
    }
    if (!error && addDatagram) {
        for (auto* entry = *result; entry;) {
            auto* address = reinterpret_cast<const sockaddr_in*>(entry->ai_addr);
            auto* duplicate = createIPv4Entry(address->sin_addr.s_addr, datagramPort, SOCK_DGRAM, entry->ai_protocol);
            if (!duplicate) { error = 0x2747; break; }
            duplicate->ai_next = entry->ai_next; entry->ai_next = duplicate; entry = duplicate->ai_next;
        }
    }
    if (error) { fallbackFreeAddressInfo(*result); *result = nullptr; }
    return error;
}
int WSAAPI fallbackGetNameInfo(const sockaddr* source, int bytes, char* node, DWORD nodeCapacity,
                              char* service, DWORD serviceCapacity, int flags) { //00597ee0,RET1c
    if (!source || static_cast<std::uint32_t>(bytes) < 0x10u) return 0x2afb;
    if (source->sa_family != AF_INET) return 0x273f;
    if ((!node || !nodeCapacity) && (!service || !serviceCapacity)) return 0x2af9;
    if ((flags & 6) == 6) return 0x2726;
    auto& address = *reinterpret_cast<const sockaddr_in*>(source);
    char portText[8] = "65535";
    if (service && serviceCapacity) {
        const char* text = nullptr;
        if (!(flags & 8)) {
            if (auto* entry = ::getservbyport(address.sin_port, flags & 0x10 ? "udp" : nullptr)) text = entry->s_name;
        }
        if (!text) { std::sprintf(portText, "%u", static_cast<unsigned>(::htons(address.sin_port))); text = portText; }
        if (serviceCapacity <= std::strlen(text)) return 0x2afb;
        std::strcpy(service, text);
    }
    if (node && nodeCapacity) {
        char* text = nullptr;
        if (!(flags & 2)) {
            if (auto* entry = ::gethostbyaddr(reinterpret_cast<const char*>(&address.sin_addr), 4, AF_INET)) text = entry->h_name;
            if (!text) {
                if (flags & 4) return mappedHostError(::WSAGetLastError());
                text = ::inet_ntoa(address.sin_addr);
            } else if (flags & 1) { if (auto* dot = std::strchr(text, '.')) *dot = 0; }
        } else text = ::inet_ntoa(address.sin_addr);
        if (nodeCapacity <= std::strlen(text)) return 0x2afb;
        std::strcpy(node, text);
    }
    return 0;
}
void initializeAddressImports() { //shared inlined lazy owner in00599878
    auto& service = GameNetworkSocketServices::Required();
    if (service.addressImports.initialized) return;
    char directory[0x108], filename[0x10c];
    if (::GetSystemDirectoryA(directory, 0x104)) {
        HMODULE module = nullptr;
        for (const auto* suffix : {"\\ws2_32", "\\wship6"}) {
            std::strcpy(filename, directory); std::strcat(filename, suffix);
            module = ::LoadLibraryA(filename);
            if (!module) continue;
            if (::GetProcAddress(module, "getaddrinfo")) break;
            ::FreeLibrary(module); module = nullptr;
        }
        if (module) {
            FARPROC functions[3]; bool complete = true;
            for (unsigned index = 0; index < 3; ++index) {
                functions[index] = ::GetProcAddress(module, service.addressFunctions[index].name);
                if (!functions[index]) { ::FreeLibrary(module); complete = false; break; }
            }
            if (complete) for (unsigned index = 0; index < 3; ++index) service.addressFunctions[index].function = functions[index];
        }
    }
    service.addressImports.initialized = 1;
}
}
GameNetworkAddressFunctionTable InitialGameNetworkAddressFunctions() noexcept {
    return {{{"getaddrinfo", reinterpret_cast<FARPROC>(&fallbackGetAddressInfo)},
             {"getnameinfo", reinterpret_cast<FARPROC>(&fallbackGetNameInfo)},
             {"freeaddrinfo", reinterpret_cast<FARPROC>(&fallbackFreeAddressInfo)}}};
}
int GetGameNetworkAddressInfo(const char* node, const char* port, const addrinfo* hints, addrinfo** result) {
    auto& service = GameNetworkSocketServices::Required();
    if (!service.addressImports.address) {
        initializeAddressImports(); service.addressImports.address = reinterpret_cast<GameNetworkAddressFunction>(service.addressFunctions[0].function);
    }
    return service.addressImports.address(node, port, hints, result);
}
int GetGameNetworkNameInfo(const sockaddr* address, int bytes, char* node, DWORD nodeCapacity, char* port, DWORD portCapacity, int flags) {
    auto& service = GameNetworkSocketServices::Required();
    if (!service.addressImports.name) {
        initializeAddressImports(); service.addressImports.name = reinterpret_cast<GameNetworkNameFunction>(service.addressFunctions[1].function);
    }
    return service.addressImports.name(address, bytes, node, nodeCapacity, port, portCapacity, flags);
}
void FreeGameNetworkAddressInfo(addrinfo* list) {
    auto& service = GameNetworkSocketServices::Required();
    if (!service.addressImports.release) {
        initializeAddressImports(); service.addressImports.release = reinterpret_cast<GameNetworkFreeAddressFunction>(service.addressFunctions[2].function);
    }
    service.addressImports.release(list);
}
}
