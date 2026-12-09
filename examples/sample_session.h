#pragma once
#include "hex_glove/hex_partner_api.h"
#include <chrono>
#include <cstring>
#include <fstream>
#include <filesystem>
#include <iostream>
#include <string>
#include <vector>

struct SampleOptions {
    std::string port, left, right, profile, profileDir;
    bool selfTest = false;
};

inline bool parseOptions(int argc, char** argv, SampleOptions& options) {
    for (int i = 1; i < argc; ++i) {
        const std::string value(argv[i]);
        if (value == "--self-test") options.selfTest = true;
        else if (value == "--wired" && i + 2 < argc && options.left.empty()) {
            options.left = argv[++i];
            options.right = argv[++i];
        } else if (value == "--profile" && i + 1 < argc && options.profile.empty()) options.profile = argv[++i];
        else if (value == "--profile-dir" && i + 1 < argc && options.profileDir.empty()) options.profileDir = argv[++i];
        else if (!value.empty() && value[0] != '-' && options.port.empty()) options.port = value;
        else return false;
    }
    return (options.port.empty() || options.left.empty()) &&
        (options.left.empty() || (!options.right.empty() && options.left != options.right)) &&
        (options.profile.empty() || options.profileDir.empty());
}

inline void usage(const char* name) {
    std::cerr << "Usage: " << name <<
        " [receiver | --wired LEFT RIGHT] [--profile FILE | --profile-dir DIR] [--self-test]\n";
}

class SampleSession {
public:
    HexGloveHandle glove = nullptr;
    HexMocapHandle mocap = nullptr;
    HexPartnerHandle partner = nullptr;

    SampleSession() = default;
    SampleSession(const SampleSession&) = delete;
    SampleSession& operator=(const SampleSession&) = delete;
    ~SampleSession() {
        if (partner) hex_partner_destroy(partner);
        if (mocap) hex_mocap_destroy(mocap);
        if (glove) hex_glove_destroy(glove);
    }

    bool initialize() {
        glove = hex_glove_create();
        mocap = glove ? hex_mocap_create(glove) : nullptr;
        return mocap != nullptr;
    }

    bool configure(const SampleOptions& options) {
        if (!options.profile.empty()) {
            std::ifstream input(std::filesystem::u8path(options.profile), std::ios::binary | std::ios::ate);
            const auto count = input.tellg();
            if (count <= 0 || count > UINT32_MAX) return false;
            std::vector<char> data(static_cast<size_t>(count));
            input.seekg(0);
            if (!input.read(data.data(), static_cast<std::streamsize>(count)) ||
                !hex_mocap_profile_import(mocap, data.data(), static_cast<uint32_t>(count))) return false;
        }
        HexPartnerConfig config{};
        config.struct_size = sizeof(config);
        if (!hex_partner_config_init(&config) ||
            options.port.size() >= sizeof(config.preferred_port_utf8) ||
            options.profileDir.size() >= sizeof(config.profile_dir_utf8)) return false;
        config.auto_detect = options.port.empty() ? 1 : 0;
        config.auto_save_profile = 0;
        config.auto_load_profile = options.profileDir.empty() ? 0 : 1;
        std::memcpy(config.preferred_port_utf8, options.port.c_str(), options.port.size() + 1);
        std::memcpy(config.profile_dir_utf8, options.profileDir.c_str(), options.profileDir.size() + 1);
        if (options.left.empty()) {
            partner = hex_partner_create(glove, mocap, nullptr, &config);
        } else {
            partner = hex_partner_create_wired(glove, mocap, nullptr, &config,
                options.left.c_str(), options.right.c_str());
        }
        return partner != nullptr;
    }

    static int64_t elapsedMs(std::chrono::steady_clock::time_point from) {
        return std::chrono::duration_cast<std::chrono::milliseconds>(
            std::chrono::steady_clock::now() - from).count();
    }
};
