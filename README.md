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

## What's New in v0.8.7.0 (Upgraded Legacy Release)

Version `0.8.7.0` is a comprehensive modernization of the classic `0.8.6.2` codebase. It preserves **100% of RonPaulCoin's original consensus, emission schedule, and wire protocol** so it communicates seamlessly with existing `0.8.6.2` nodes while eliminating over a decade of technical debt, dead network bloat, and 32-bit stability limits:

1. **Purged Dead 2013 Litecoin Nodes & Added Live Seeders (`src/net.cpp`)**
   - Removed all defunct 2013/2014 Litecoin DNS seeders (`litecointools.com`, `weminemnc.com`, etc.) and obsolete hardcoded Litecoin fallback IPs that previously wasted node sockets and bandwidth.
   - Configured `seed.realtrueog.com` and `realtrueog.com` (`23.94.111.150:9027`) as the primary DNS seeders and fallback node for instant out-of-the-box peer discovery.

2. **Native 64-Bit Architecture & Modern C++17 / OpenSSL 1.1+ / 3.0 Support**
   - Upgraded from legacy 32-bit (x86) to native 64-bit (`x86_64`), eliminating the 2 GB virtual memory ceiling and out-of-memory crashes during blockchain sync or reindexing.
   - Modernized `CBigNum` (`src/bignum.h`), Boost ASIO networking (`io_context`), and OpenSSL 1.1+/3.0 cryptographic routines while forcing explicit-curve DER `CPrivKey` encoding (`OPENSSL_EC_EXPLICIT_CURVE`) and linking against **Berkeley DB 4.8.30** (B-tree v9) for 100% native `wallet.dat` compatibility across `0.8.6.2`, `0.8.7.0`, and `v22`.

3. **Modern Hardened Checkpoints & Fast Sync (`src/checkpoints.cpp`, `src/main.cpp`)**
   - Added hardened chain checkpoints up to Block `2,231,100` (`0x995af506abece7afd48265438ac9ec9240a6e945a6784a3503cf00811068c13e`, November 2026) and updated `ComputeMinWork` for Kimoto Gravity Well per-block retargeting.
   - Drastically accelerates initial block download (skipping redundant historical signature verification prior to the checkpoint), fixes GUI sync progress percentage estimates, and protects the chain against deep historical reorganization attacks.

4. **LevelDB Scaling & Automatic Berkeley DB Log Purging (`src/db.cpp`, `src/leveldb.h`)**
   - Increased default LevelDB cache (`-dbcache`) from 25 MB to 256 MB with 256 open file descriptors for faster disk I/O and chain verification.
   - Enabled `DB_LOG_AUTO_REMOVE` and live runtime `DB_ARCH_REMOVE` log archiving so 24/7 nodes and desktop wallets automatically purge old `database/log.*` files instead of accumulating gigabytes of disk clutter.

5. **Retired Legacy Alert System & Security Hardening (`src/alert.cpp`, `src/script.cpp`)**
   - Neutralized the obsolete 2011 Satoshi/Litecoin network alert public key by default (`-alerts=0`) and disabled centralized sync-checkpoint overrides by default (`-checkpointenforce=0`) to immunize nodes against remote alert spoofing.
   - Enforced canonical Low-S ECDSA signatures on newly created transactions to mitigate third-party transaction malleability.
   - Fixed the RPC `ValueFromAmount` validation cap (`MAX_MONEY = 2,100,000 RPC`) and isolated `nTargetTimespan` in `GetNextWorkRequired` to prevent state mutation across block evaluations.

6. **Mempool Anti-Spam Cap & Persistent IP Ban List (`src/main.cpp`, `src/net.cpp`)**
   - Added a configurable mempool transaction ceiling (`-maxmempooltx`, default `50,000` unconfirmed transactions) to protect node RAM from transaction flooding.
   - Implemented persistent IP ban storage (`banlist.dat`) so misbehaving or malicious peers remain banned across wallet and daemon restarts.

7. **Zero-Config Daemon & Modern Qt5 GUI (`src/bitcoinrpc.cpp`, `src/qt/`)**
   - `ronpaulcoind` now automatically generates a cryptographically random 32-byte Base58 `rpcpassword` in `ronpaulcoin.conf` on first launch if no configuration file exists.
   - Updated the Qt5 GUI with live `Rescanning... X%` startup progress, updated 2026 copyright metadata, clean `v0.8.7.0` release versioning, and the new `0.8.7` application icon, splashscreen, and About artwork.

## Quick Start & Upgrading from v0.8.6.2

> **Upgrading from v0.8.6.2?** Close your old wallet completely (and back up `wallet.dat`), then delete `peers.dat` from your RonPaulCoin data directory so stale 2013 peers are cleared.  
> Also remove any old `nodnsseed=1` or `connect=` workarounds from `ronpaulcoin.conf` before launching `v0.8.7.0` so built-in DNS seeding and peer discovery work automatically.

Both `ronpaulcoin-qt` and `ronpaulcoind` automatically connect to the live network out of the box with no config file required. See [`ronpaulcoin.conf.example`](ronpaulcoin.conf.example) for optional settings such as:

```ini
addnode=seed.realtrueog.com
addnode=23.94.111.150
```

## License

RonPaulCoin is released under the terms of the MIT license. See `COPYING` for more information or see [https://opensource.org/licenses/MIT](https://opensource.org/licenses/MIT).
