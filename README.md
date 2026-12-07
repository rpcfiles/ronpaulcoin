RonPaulCoin integration/staging tree
================================

http://www.ronpaulcoin.org

Copyright (c) 2009-2013 Bitcoin Developers

Copyright (c) 2013-2014 RonPaulCoin Developers (colinistheman,onaboat,Tranz,Dajackal)

What is RonPaulCoin?
----------------

RonPaulCoin is a more rare version of Bitcoin using scrypt as a proof-of-work algorithm.
 - 2.0 minute block targets
 - subsidy halves in 1051k blocks (~4 years)
 - ~2.1 million total coins
 - 1 coin per block
 - Difficulty retarget every block using Kimoto Gravity Well +Time Warp fix

For more information, as well as an immediately useable, binary version of
the RonPaulCoin client sofware, see http://www.ronpaulcoin.org.

License
-------

RonPaulCoin is released under the terms of the MIT license. See `COPYING` for more
information or see http://opensource.org/licenses/MIT.

Development process
-------------------

Developers work in their own trees, then submit pull requests when they think
their feature or bug fix is ready.

If it is a simple/trivial/non-controversial change, then one of the RonPaulCoin
development team members simply pulls it.

If it is a *more complicated or potentially controversial* change, then the patch
submitter will be asked to start a discussion (if they haven't already) on the
[mailing list](http://sourceforge.net/mailarchive/forum.php?forum_name=bitcoin-development).

The patch will be accepted if there is broad consensus that it is a good thing.
Developers should expect to rework and resubmit patches if the code doesn't
match the project's coding conventions (see `doc/coding.txt`) or are
controversial.

The `master` branch is regularly built and tested, but is not guaranteed to be
completely stable. [Tags](https://github.com/bitcoin/bitcoin/tags) are created
regularly to indicate new official, stable release versions of RonPaulCoin.

Testing
-------

Testing and code review is the bottleneck for development; we get more pull
requests than we can review and test. Please be patient and help out, and
remember this is a security-critical project where any mistake might cost people
lots of money.

### Automated Testing

Developers are strongly encouraged to write unit tests for new code, and to
submit new unit tests for old code.

Unit tests for the core code are in `src/test/`. To compile and run them:

    cd src; make -f makefile.unix test

Unit tests for the GUI code are in `src/qt/test/`. To compile and run them:

    qmake BITCOIN_QT_TEST=1 -o Makefile.test bitcoin-qt.pro
    make -f Makefile.test
    ./ronpaulcoin-qt_test

Upgraded Wallet (v0.8.7.0)
--------------------------
This modernized version preserves 100% of RonPaulCoin's historic consensus,
emissions, and chain rules while upgrading performance, stability, and toolchain compatibility:
- **Active Seed Nodes**: Integrated live seeds including `realtrueog.com` (`23.94.111.150:9027`), `91.206.16.214:9027`, and `85.19.25.38:9027`.
- **Modern Compiler & Dependency Support**: Built with `-std=c++17`, supporting OpenSSL 1.1+/3.0 (opaque BIGNUM encapsulation) and modern Boost/Qt.
- **LevelDB & Cache Scaling**: Default database cache increased from 25 MB to 100 MB, with 256 open file descriptors for faster sync and reindexing.
- **Security Hardening**: Enforced canonical Low-S signatures on newly created transactions to eliminate third-party malleability; fixed RPC amount validation cap; disabled centralized broadcast sync-checkpoint overrides by default (`checkpointenforce=0`).
- **Consensus Bug Fixes**: Isolated `nTargetTimespan` in `GetNextWorkRequired` to prevent global state mutation during chain re-evaluations.


