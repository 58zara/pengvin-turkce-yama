#include <cstdarg>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <dirent.h>
#include <fstream>
#include <string>
#include <unordered_map>
#include "pengvin_mod.hpp"

static constexpr uintptr_t CALL_SITE_RVA = 0x3758453;
static constexpr uintptr_t AFTER_CALL_RVA = 0x375845b;

static std::unordered_map<uint32_t, std::string> g_translations;
static thread_local uint32_t t_last_hash = 0;
static FILE* g_log = nullptr;
static int g_hits = 0;
static int g_matches = 0;

static void log_msg(const char* fmt, ...) {
    if (!g_log) return;
    va_list args;
    va_start(args, fmt);
    vfprintf(g_log, fmt, args);
    va_end(args);
    fflush(g_log);
}

static std::string apply_safe_font(const std::string& in) {
    std::string out;
    out.reserve(in.size());
    for (size_t i = 0; i < in.size(); ++i) {
        unsigned char c = static_cast<unsigned char>(in[i]);
        if (c == 0xC4 && i + 1 < in.size()) {
            unsigned char n = static_cast<unsigned char>(in[i + 1]);
            if (n == 0x9F) { out.push_back('g'); ++i; continue; }
            if (n == 0x9E) { out.push_back('G'); ++i; continue; }
            if (n == 0xB1) { out.push_back('i'); ++i; continue; }
            if (n == 0xB0) { out.push_back('I'); ++i; continue; }
        } else if (c == 0xC5 && i + 1 < in.size()) {
            unsigned char n = static_cast<unsigned char>(in[i + 1]);
            if (n == 0x9F) { out.push_back('s'); ++i; continue; }
            if (n == 0x9E) { out.push_back('S'); ++i; continue; }
        }
        out.push_back(static_cast<char>(c));
    }
    return out;
}

static void load_tsv_dir(const std::string& dir_path) {
    DIR* dir = opendir(dir_path.c_str());
    if (!dir) {
        log_msg("DIR OPEN FAILED: %s\n", dir_path.c_str());
        return;
    }
    int files = 0;
    struct dirent* ent;
    while ((ent = readdir(dir)) != nullptr) {
        std::string name = ent->d_name;
        if (name.size() < 4 || name.substr(name.size() - 4) != ".tsv") continue;
        if (name == "dump_en.tsv" || name == "ornek.tsv") continue;

        std::ifstream f(dir_path + "/" + name);
        std::string line;
        while (std::getline(f, line)) {
            if (line.empty() || line[0] == '#') continue;
            size_t tab = line.find('\t');
            if (tab == std::string::npos) continue;
            std::string hex = line.substr(0, tab);
            std::string text = line.substr(tab + 1);
            if (!text.empty() && text.back() == '\r') text.pop_back();
            uint32_t hash = static_cast<uint32_t>(std::strtoul(hex.c_str(), nullptr, 16));
            if (hash != 0) {
                g_translations[hash] = apply_safe_font(text);
            }
        }
        ++files;
    }
    closedir(dir);
    log_msg("Loaded %d files, %zu entries from %s\n", files, g_translations.size(), dir_path.c_str());
}

static void on_call_before(uintptr_t /*user*/, pengvin_regs_t* regs) {
    uint32_t rdx = static_cast<uint32_t>(regs->rdx);
    if (g_hits < 15) {
        ++g_hits;
        log_msg("BEFORE #%d | rdx=0x%x\n", g_hits, rdx);
    }
    t_last_hash = rdx;
}

static void on_call_after(uintptr_t /*user*/, pengvin_regs_t* regs) {
    if (t_last_hash == 0 || regs->rax == 0) {
        t_last_hash = 0;
        return;
    }
    auto it = g_translations.find(t_last_hash);
    if (it != g_translations.end()) {
        uint64_t* q = reinterpret_cast<uint64_t*>(regs->rax);
        const char* orig = reinterpret_cast<const char*>(q[1]);
        if (g_matches < 10) {
            ++g_matches;
            log_msg("PATCH #%d | hash=0x%x vtable=0x%lx orig=\"%s\" -> \"%s\"\n",
                    g_matches, t_last_hash, (unsigned long)q[0],
                    orig ? orig : "null", it->second.c_str());
        }
        q[1] = reinterpret_cast<uint64_t>(it->second.c_str());
    }
    t_last_hash = 0;
}

static uint32_t dummy_tick() { return 0; }

extern "C" PENGVIN_MOD_EXPORT bool pengvin_mod_entry(const pengvin_host_api_t* host, pengvin_mod_callbacks_t* callbacks) {
    // g_log = fopen("/tmp/tr_yama_debug.log", "w");
    std::string mod_dir(reinterpret_cast<const char*>(host->mod_dir.data), host->mod_dir.len);
    load_tsv_dir(mod_dir);

    uintptr_t t1 = host->title_base + CALL_SITE_RVA;
    uintptr_t t2 = host->title_base + AFTER_CALL_RVA;
    uint8_t b1[8] = {0}, b2[8] = {0};
    host->memory.read(t1, b1, sizeof(b1));
    host->memory.read(t2, b2, sizeof(b2));

    bool ok1 = host->hooks.stage_entry(host->hooks.ctx, t1, b1, 5, on_call_before, nullptr, 0, nullptr);
    bool ok2 = host->hooks.stage_entry(host->hooks.ctx, t2, b2, 5, on_call_after, nullptr, 0, nullptr);
    log_msg("ok1=%d ok2=%d\n", ok1 ? 1 : 0, ok2 ? 1 : 0);

    return pengvin::start_tick(host, callbacks, dummy_tick);
}
