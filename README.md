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
./primematch_main server 127.0.0.1 8081
./primematch_main client 0 127.0.0.1 8080 127.0.0.1 8081
./primematch_main client 1 127.0.0.1 8080 127.0.0.1 8081
or
./primematch_main server 127.0.0.1 8081 > ../resultwan/server.log 2>&1 & ./primematch_main client 0 127.0.0.1 8080 127.0.0.1 8081 > ../resultwan/client0.log 2>&1 & ./primematch_main client 1 127.0.0.1 8080 127.0.0.1 8081 > ../resultwan/client1.log 2>&1



./filtermatch_main server 127.0.0.1 8081
./filtermatch_main client 0 127.0.0.1 8080 127.0.0.1 8081
./filtermatch_main client 1 127.0.0.1 8080 127.0.0.1 8081
or 
./filtermatch_main server 127.0.0.1 8081 > ../resultwan/server.log 2>&1 & ./filtermatch_main client 0 127.0.0.1 8080 127.0.0.1 8081 > ../resultwan/client0.log 2>&1 & ./filtermatch_main client 1 127.0.0.1 8080 127.0.0.1 8081 > ../resultwan/client1.log 2>&1 


sudo tc qdisc del dev lo root 

sudo tc qdisc add dev lo root handle 1: htb default 10

tc class add dev lo parent 1: classid 1:10 htb rate 50mbit ceil 50mbit

tc qdisc add dev lo parent 1:10 handle 10: netem delay 20ms 5ms loss 0.1% limit 250

sudo tc qdisc del dev lo root 

