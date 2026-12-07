# RonPaulCoin (v0.8.7.0)

**GitHub:** [https://github.com/rpcfiles/ronpaulcoin](https://github.com/rpcfiles/ronpaulcoin)  
**Live Node & Explorer:** [https://realtrueog.com](https://realtrueog.com)

Copyright (c) 2009-2026 The Bitcoin Developers  
Copyright (c) 2013-2014 The Original RonPaulCoin Developers (colinistheman, onaboat, Tranz, Dajackal)  
Copyright (c) 2014-2026 RonPaulCoin Lead Maintainer & Developer (renmore)

## What is RonPaulCoin?

RonPaulCoin (RPC) is a scarce, decentralized peer-to-peer cryptocurrency launched in late 2013 using Scrypt as its proof-of-work algorithm.
 - **Block Time Target:** 2.0 minutes
 - **Block Reward:** 1 RPC per block (halves every 1,051,200 blocks / ~4 years)
 - **Maximum Supply:** ~2.1 million total coins (10x rarer than Bitcoin)
 - **Difficulty Adjustment:** Retargets every block using Kimoto Gravity Well (KGW) + Time Warp fix
 - **P2P Port:** `9027` | **RPC Port:** `9026`

For live network infrastructure, DNS seeding, and block explorer status, see [https://realtrueog.com](https://realtrueog.com). Source code and official releases are hosted at [https://github.com/rpcfiles/ronpaulcoin](https://github.com/rpcfiles/ronpaulcoin).

## What's New in v0.8.7.0

Version `0.8.7.0` is a drop-in, native 64-bit modernization of the classic `0.8.6.2` client that preserves **100% of RonPaulCoin's original consensus rules, emission schedule, and wire protocol**:

- **Zero-config networking & anti-Litecoin isolation:** Stripped all defunct 2013 Litecoin DNS seeds and legacy `pnSeed[]` IPs, added live `seed.realtrueog.com` / `realtrueog.com` discovery (`23.94.111.150:9027`), and added permanent mainnet `:9333` peer-gossip/dial filtering plus case-insensitive Litecoin user-agent rejection during the P2P handshake to eliminate false "Out of sync" warnings.
- **100% legacy `wallet.dat` & consensus compatibility:** Statically linked against **Berkeley DB 4.8.30** (`B-tree v9`) with explicit-curve DER `CPrivKey` serialization (`OPENSSL_EC_EXPLICIT_CURVE`) and canonical Low-S ECDSA signatures for seamless compatibility across `0.8.6.2`, `0.8.7.0`, and `v22`.
- **Modern 64-bit Windows Qt5 GUI & Linux OpenSSL 3.0 / POSIX builds:** Native `x86_64` Windows release with pruned runtime DLLs plus splashscreen and About-dialog framing fixes, alongside a stripped Linux `ronpaulcoind` binary statically linking Boost + BDB 4.8.30 against standard system OpenSSL 3.0 (`libssl.so.3` / `libcrypto.so.3`).
- **Sync & visual polish:** Raised default `-dbcache` to `256` MB, updated mainnet hardened checkpoints through Block `2,231,100`, added live `Rescanning... X%` wallet rescan progress reporting, automatic BDB log purging, mempool anti-spam cap, persistent `banlist.dat`, and refreshed RonPaulCoin `0.8.7` icon, splashscreen, and About artwork.

## Quick Start & Upgrading from v0.8.6.2

> **Upgrading from v0.8.6.2?** Close your old wallet completely (and back up `wallet.dat`), and remove any old `nodnsseed=1` or `connect=` workarounds from `ronpaulcoin.conf` before launching `v0.8.7.0`.  
> You may also optionally delete `peers.dat` from your RonPaulCoin data directory for clean peer-table hygiene (built-in `:9333` and Litecoin filtering protects you either way).

Both `ronpaulcoin-qt` and `ronpaulcoind` connect and sync automatically out of the box with no configuration file required. See [`ronpaulcoin.conf.example`](ronpaulcoin.conf.example) for optional settings such as:

```ini
addnode=seed.realtrueog.com
addnode=23.94.111.150
```

## License

RonPaulCoin is released under the terms of the MIT license. See `COPYING` for more information or see [https://opensource.org/licenses/MIT](https://opensource.org/licenses/MIT).
