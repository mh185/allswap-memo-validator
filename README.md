# AllSwap Memo & Address Validator (C++17 CLI)

**allswap-memo-validator** is a lightweight, zero-dependency MIT-licensed C++17 command-line utility and embeddable header implementation for pre-flight cryptocurrency address syntax, prefix, and memo/destination-tag validation across major UTXO, EVM, Move, and account-based blockchain networks. Built as a native companion to the [AllSwap Web3 Address Validator](https://allswap.io/tools/address-validator) and [AllSwap Cross-Chain Platform](https://allswap.io/), it helps wallets, custody scripts, treasury automation pipelines, and developer tooling catch malformed recipient addresses or invalid custodial memo tags before transactions are broadcast.

## Why Pre-Flight Address & Memo Validation Matters

Cross-chain transfers and automated treasury payouts frequently fail—or result in permanently unrecoverable funds—because of subtle address formatting mistakes or missing/malformed destination tags:

- **EVM Chains (ETH, ARB, OP, BASE, BSC, MATIC, AVAX)**: Validates strict 42-character hexadecimal prefixes (`0x`) and 20-byte hex structure prior to RPC submission.
- **Bitcoin (BTC)**: Differentiates Legacy Base58 P2PKH/P2SH (`1...`, `3...`) and Bech32/Bech32m SegWit/Taproot (`bc1...`) address shapes.
- **Solana (SOL) & TRON (TRX)**: Enforces strict Base58 character set boundaries and expected public key lengths (`32-44` chars for Solana, `34` chars `T...` for TRON).
- **Memo / Tag-Bearing Networks (XRP, XLM, TON)**: Custodial exchanges and cross-chain bridges on Ripple (`XRP`), Stellar (`XLM`), and The Open Network (`TON`) rely on numeric Destination Tags (`uint32`), 28-byte memo strings, or transfer comments. `allswap-memo-validator` explicitly flags `memo_required` metadata and validates numeric Destination Tags on XRP before payout execution.

## Installation & Build

Compile with any standard C++17 compiler (`clang++` or `g++`):

```sh
make
make test
sudo make install PREFIX=/usr/local
```

On macOS via MacPorts (pending submission), it installs directly as `allswap-memo-validator`.

## Usage

```sh
allswap-memo-validator ETH 0x742d35Cc6634C0532925a3b844Bc454e4438f44e
# {"valid":true,"chain":"ETH","memo_required":false,"memo_rule":"none","detail":"Valid EVM 20-byte hex address"}

allswap-memo-validator XRP rPT1Sjq2YGrBMTttX4GZHjKu9dyfzbpAYe 123456
# {"valid":true,"chain":"XRP","memo_required":true,"memo_rule":"uint32_tag","detail":"Valid XRP address (Destination Tag supported)"}
```

## Ecosystem & Related Repositories

- Live Web Validator (46+ chains): [https://allswap.io/tools/address-validator](https://allswap.io/tools/address-validator)
- AllSwap Platform: [https://allswap.io/](https://allswap.io/)
- Multi-Language Reference Suite: [https://github.com/mh185/multichain-memo-address-validator](https://github.com/mh185/multichain-memo-address-validator)
- Updates & Security Advisories: [https://x.com/allswapio](https://x.com/allswapio)

## License

Released under the [MIT License](LICENSE).
