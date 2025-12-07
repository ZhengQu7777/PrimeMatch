# FilterMatch: A Lightweight Inventory Matching Framework with Privacy Protection
[Paper](#paper) | [Usage](#usage) | [Citation](#citation) | [Video](#video)

---

This repository contains the official code for our xxx paper FilterMatch: A Lightweight Inventory Matching Framework with Privacy Protection. We design MPCFormer to protect users' data privacy by using Secure Multiparty Computation(MPC). It also meets other real-world requirements.

---

## Usage

To install necessary packages, install the transformer directory in editor mode:

```bash
git clone [https://github.com/McCree177/MPCFormer](https://github.com/McCree177/MPCFormer)
cd MPCFormer/transformers
pip install -e .
```

./primematch_main client 0 127.0.0.1 8080 127.0.0.1 8081
./primematch_main client 1 127.0.0.1 8080 127.0.0.1 8081
./primematch_main server 127.0.0.1 8081
