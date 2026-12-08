# BGP path-vector demonstration
Reject paths containing own AS; select shortest AS_PATH assuming equal higher-priority policies. This is NOT full BGP or TCP 179 peering.

`gcc bgp.c -o bgp` then `./bgp`

Input: `100 3` then `3 200 300 400`, `2 200 100`, `2 500 400`. Selected: 500 400.
