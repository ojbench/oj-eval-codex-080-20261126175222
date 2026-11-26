# Solution

Use the given pairs as the edges of an undirected graph. A valid banquet is
a simple odd cycle of length at least three.

Every simple cycle belongs to a single vertex-biconnected component. Bipartite
components have no odd cycles. In a non-bipartite biconnected component, every
vertex lies on an odd cycle: take an odd cycle and, for any vertex outside it,
two internally disjoint paths from that vertex to distinct cycle vertices.
The two arcs of the odd cycle have different parity, so one arc together with
the paths forms an odd cycle through the vertex.

Tarjan's edge-stack algorithm extracts these components. DFS tree depth parity
colors each component's spanning tree. A component is non-bipartite exactly
when one of its edges joins equal parities. Mark all vertices of those
components and count the unmarked vertices. Articulation vertices may occur in
several components, so marks are never cleared.

The DFS is iterative to handle long paths without recursion overflow. Each
vertex and edge is processed a constant number of times, giving O(n + m)
time and O(n + m) memory.

Build with `cmake . && make`; the resulting executable is `code`.
