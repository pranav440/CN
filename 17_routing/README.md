# 17. Shortest path, RIP and OSPF

Concept: Dijkstra finds shortest paths on nonnegative graphs; Bellman-Ford repeatedly relaxes links. OSPF uses Dijkstra; RIP uses distance-vector routing with hop count.

Logic: Matrix cost -> initialize distance to infinity, source=0 -> choose min unvisited (Dijkstra) or repeat relaxation N-1 times (Bellman-Ford) -> find next hop.

RIP hop count maximum 15; OSPF link cost and LSA. BGP uses policy. Dijkstra needs nonnegative weights.

Notes: Algorithm simulation, not a deployed RIP/OSPF router. For RIP-style hop count, use 1 for every direct link. Bellman-Ford mode computes shortest paths, not actual RIP updates/16-hop limit. OSPF deployment via Packet Tracer is separate.

## Compile and execute

```text
gcc routing.c -o routing
./routing
```

## Practice example

```text
4
0 2 4 0
2 0 1 7
4 1 0 3
0 7 3 0
1 1
Costs from 1: 0,2,3,6. Next hop for nodes 2-4 = 2.
```

Sample output: routing.c

```text
Nodes (1-20): Cost matrix (0 means no link; diagonal 0):
Source (1-4), mode (1=Dijkstra, 2=Bellman-Ford): Destination Cost Next-hop
1 0 1
2 2 2
3 3 2
4 6 2
```
