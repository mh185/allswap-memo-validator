#include <algorithm>
#include <cctype>
#include <iostream>
#include <regex>
#include <string>
#include <vector>

namespace allswap {

struct ValidationResult {
    bool valid;
    std::string chain;
    bool memo_required;
    std::string memo_rule;
    std::string detail;
};

inline bool is_hex(const std::string& s, size_t start, size_t len) {
    if (s.size() != start + len) return false;
    for (size_t i = start; i < s.size(); ++i) {
        if (!std::isxdigit(static_cast<unsigned char>(s[i]))) return false;
    }
    return true;
}

inline bool is_base58(const std::string& s) {
    static const std::string alphabet = "123456789ABCDEFGHJKLMNPQRSTUVWXYZabcdefghijkmnopqrstuvwxyz";
    if (s.empty()) return false;
    for (char c : s) {
        if (alphabet.find(c) == std::string::npos) return false;
    }
    return true;
}

inline ValidationResult validate_address(const std::string& chain_in, const std::string& addr, const std::string& memo = "") {
    std::string chain = chain_in;
    std::transform(chain.begin(), chain.end(), chain.begin(), ::toupper);

    if (chain == "ETH" || chain == "ARB" || chain == "OP" || chain == "BASE" || chain == "BSC" || chain == "MATIC" || chain == "AVAX") {
        bool ok = addr.size() == 42 && addr[0] == '0' && (addr[1] == 'x' || addr[1] == 'X') && is_hex(addr, 2, 40);
        return {ok, chain, false, "none", ok ? "Valid EVM 20-byte hex address" : "Invalid EVM address format"};
    }
    if (chain == "BTC") {
        bool bech32 = addr.rfind("bc1", 0) == 0 && addr.size() >= 42 && addr.size() <= 62;
        bool legacy = (addr[0] == '1' || addr[0] == '3') && addr.size() >= 26 && addr.size() <= 35 && is_base58(addr);
        bool ok = bech32 || legacy;
        return {ok, chain, false, "none", ok ? "Valid Bitcoin address format" : "Invalid Bitcoin address format"};
    }
    if (chain == "SOL") {
        bool ok = addr.size() >= 32 && addr.size() <= 44 && is_base58(addr);
        return {ok, chain, false, "optional", ok ? "Valid Solana Base58 public key" : "Invalid Solana address"};
    }
    if (chain == "XRP") {
        bool ok = !addr.empty() && addr[0] == 'r' && addr.size() >= 25 && addr.size() <= 35 && is_base58(addr);
        bool memo_ok = memo.empty() || std::all_of(memo.begin(), memo.end(), ::isdigit);
        return {ok && memo_ok, chain, true, "uint32_tag", (ok && memo_ok) ? "Valid XRP address (Destination Tag supported)" : "Invalid XRP address or non-numeric Destination Tag"};
    }
    if (chain == "XLM") {
        bool ok = addr.size() == 56 && addr[0] == 'G';
        return {ok, chain, true, "memo_text_28", ok ? "Valid Stellar G-account (Memo required for custodial deposits)" : "Invalid Stellar address"};
    }
    if (chain == "TRX") {
        bool ok = addr.size() == 34 && addr[0] == 'T' && is_base58(addr);
        return {ok, chain, false, "none", ok ? "Valid TRON Base58Check length" : "Invalid TRON address"};
    }
    if (chain == "TON") {
        bool ok = (addr.rfind("EQ", 0) == 0 || addr.rfind("UQ", 0) == 0) && addr.size() == 48;
        return {ok, chain, true, "comment_optional", ok ? "Valid TON user-friendly address" : "Invalid TON address"};
    }
    return {false, chain, false, "unknown", "Unsupported chain identifier"};
}

} // namespace allswap

int main(int argc, char* argv[]) {
    if (argc == 2 && std::string(argv[1]) == "--test") {
        auto r1 = allswap::validate_address("ETH", "0x742d35Cc6634C0532925a3b844Bc454e4438f44e");
        auto r2 = allswap::validate_address("XRP", "rPT1Sjq2YGrBMTttX4GZHjKu9dyfzbpAYe", "123456");
        auto r3 = allswap::validate_address("XRP", "rPT1Sjq2YGrBMTttX4GZHjKu9dyfzbpAYe", "badtag");
        if (!r1.valid || !r2.valid || r3.valid) {
            std::cerr << "Self-test failed\n";
            return 1;
        }
        std::cout << "All self-tests passed\n";
        return 0;
    }
    if (argc < 3) {
        std::cout << "Usage: allswap-memo-validator <CHAIN> <ADDRESS> [MEMO]\n"
                  << "       allswap-memo-validator --test\n"
                  << "Docs:  https://allswap.io/tools/address-validator\n";
        return argc == 1 ? 0 : 2;
    }
    std::string memo = argc >= 4 ? argv[3] : "";
    auto res = allswap::validate_address(argv[1], argv[2], memo);
    std::cout << "{\"valid\":" << (res.valid ? "true" : "false")
              << ",\"chain\":\"" << res.chain << "\""
              << ",\"memo_required\":" << (res.memo_required ? "true" : "false")
              << ",\"memo_rule\":\"" << res.memo_rule << "\""
              << ",\"detail\":\"" << res.detail << "\"}\n";
    return res.valid ? 0 : 1;
}
