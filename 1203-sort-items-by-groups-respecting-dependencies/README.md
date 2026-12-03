# 1203. Sort Items by Groups Respecting Dependencies

---

![Difficulty](https://img.shields.io/badge/Difficulty-Hard-red)  ![Language](https://img.shields.io/badge/Language-C%2B%2B-blue)

---

## Problem

https://leetcode.com/problems/sort-items-by-groups-respecting-dependencies/

---

## Language

C++

---

## Explanation

Two-level Topological Sorting + Grouping.

However, it introduces two important optimizations:
1. CSR (Compressed Sparse Row) representation instead of vector<vector<int>> for storing graphs.
2. Counting-sort-style grouping instead of independently topologically sorting the items inside every group.
These changes reduce memory overhead and avoid doing unnecessary topological sorting.

Let's understand the complete implementation.

1. Overall working
Your code follows these steps:
1. Assign a unique group to every ungrouped item.
2. Count the edges and calculate the incoming-edge counts (indegrees).
3. Build the item graph and group graph using CSR.
4. Topologically sort the groups.
5. Topologically sort all items globally.
6. Rearrange the globally sorted items into contiguous group blocks using the group ordering.
The interesting part is step 5.

Unlike the previous solution, your code does not separately topologically sort the items inside each group.

Instead, it performs one global item-level topological sort and then rearranges its output according to the group ordering.

We will examine why this works.

2. Assign unique groups to ungrouped items
int G = m;

for (int i = 0; i < n; i++)
    if (group[i] == -1)
        group[i] = G++;


Initially, m represents the number of existing groups.

Every item with group[i] == -1 receives a new, unique group identifier.

For example:
n = 8;
m = 2;

group = {-1, -1, 1, 0, 0, 1, 0, -1};


After processing:
group = {2, 3, 1, 0, 0, 1, 0, 4};


Now:
- Group 0 contains items 3, 4, 6.
- Group 1 contains items 2, 5.
- Group 2 contains item 0.
- Group 3 contains item 1.
- Group 4 contains item 7.
G is now 5, representing the total number of groups, including newly created groups.

This is necessary because every item must belong to exactly one group.

3. Understanding CSR – Compressed Sparse Row
This is the most important implementation optimization.

Your code does not use:
vector<vector<int>> itemGraph(n);
vector<vector<int>> groupGraph(G);


Instead, it stores the graphs in flat arrays.

This representation is called CSR (Compressed Sparse Row).
3.1 Why do we need CSR?
Imagine a graph with five nodes:
0 → 1, 2
1 → 3
2 → 3, 4
3 → 4
4 → Nothing


Using vector<vector<int>>, we would have five separate adjacency vectors.

Each vector manages its own memory allocation. This creates additional memory overhead and potentially many small allocations.

CSR stores all edges in one continuous array and uses another array to identify where each node's edges begin and end.

For our example:
adj = {1, 2, 3, 3, 4, 4};


And:
st = {0, 2, 3, 5, 6, 6};


The representation becomes:
Node	Start	End	Neighbours
0	0	2	1, 2
1	2	3	3
2	3	5	3, 4
3	5	6	4
4	6	6	None

To access the neighbours of node u:
for (int e = st[u]; e < st[u + 1]; e++) {
    int v = adj[e];
}


This is exactly what your topological sorting function does.

The important point: CSR changes how the graph is stored, not the graph algorithm itself.
3.2 Initialize the CSR arrays
vector<int> ist(n + 2, 0), gst(G + 2, 0);

vector<int> iin(n, 0), gin(G, 0);

int ie = 0, ge = 0;


There are two graphs, so we maintain separate arrays.
Variable	Meaning
ist	Starting positions of item graph adjacency lists
gst	Starting positions of group graph adjacency lists
iin	Indegree of each item
gin	Indegree of each group
ie	Total number of item graph edges
ge	Total number of group graph edges

Why do we need two graphs?
- Item graph: represents dependencies between individual items.
- Group graph: represents dependencies between different groups.

4. First pass: Count edges and indegrees
for (int i = 0; i < n; i++) {
    for (int b : beforeItems[i]) {
        ist[b + 1]++;
        iin[i]++;
        ie++;

        if (group[b] != group[i]) {
            gst[group[b] + 1]++;
            gin[group[i]]++;
            ge++;
        }
    }
}


Let's understand this carefully.

Suppose:
beforeItems[4] = {3, 6};


This means:
- Item 3 must come before item 4.
- Item 6 must come before item 4.
Therefore, we create these directed edges:
3 → 4
6 → 4


A. Count item graph edges
ist[b + 1]++;
iin[i]++;
ie++;


For every dependency b → i:
- ist[b + 1]++ counts one outgoing edge from node b.
- iin[i]++ increases the indegree of item i.
- ie++ counts the total number of item graph edges.
Remember:

Indegree = Number of incoming edges.

For example:
3 → 4
6 → 4


Item 4 has an indegree of 2.
B. Count group graph edges
if (group[b] != group[i]) {
    gst[group[b] + 1]++;
    gin[group[i]]++;
    ge++;
}


We create a group-level edge only when the two items belong to different groups.

Suppose:
Item 6 belongs to Group 0.
Item 1 belongs to Group 3.

Item 6 must come before Item 1.


Then we create:
Group 0 → Group 3


But if both items belong to the same group, we do not create a group-level edge.

Important: Your implementation includes every dependency in the item graph, including dependencies between different groups. The group graph contains the additional group-level dependencies.

This distinction becomes important later.

5. Calculate the starting positions
for (int i = 0; i < n; i++)
    ist[i + 1] += ist[i];

for (int i = 0; i < G; i++)
    gst[i + 1] += gst[i];


This is called a prefix sum.

The first pass counted how many outgoing edges each node has. Now we calculate where each node's adjacency list should begin in the flat array.

Consider:
Outgoing edge counts = {2, 1, 2, 1, 0};


The prefix sum becomes:
st = {0, 2, 3, 5, 6, 6};


This tells us:
- Node 0 occupies positions [0, 2).
- Node 1 occupies positions [2, 3).
- Node 2 occupies positions [3, 5).
- Node 3 occupies positions [5, 6).
- Node 4 occupies positions [6, 6).
The same operation is performed for both graphs.

6. Allocate flat adjacency arrays
vector<int> iadj(ie), gadj(ge);

vector<int> ipos(ist.begin(), ist.begin() + n);
vector<int> gpos(gst.begin(), gst.begin() + G);


Here:
- iadj stores all item graph edges.
- gadj stores all group graph edges.
- ipos stores the next available position for each item.
- gpos stores the next available position for each group.
Why do we need ipos and gpos?

Because we already know where every node's adjacency list begins.

We need temporary pointers to fill those positions without overwriting the original starting positions.

7. Second pass: Build the graphs
for (int i = 0; i < n; i++) {
    for (int b : beforeItems[i]) {
        iadj[ipos[b]++] = i;

        if (group[b] != group[i])
            gadj[gpos[group[b]]++] = group[i];
    }
}


Let's break this down.
A. Build the item graph
iadj[ipos[b]++] = i;


This inserts the edge:
b → i


For example:
Item 6 must come before Item 4.


The edge is stored in the adjacency list of item 6.
B. Build the group graph
if (group[b] != group[i])
    gadj[gpos[group[b]]++] = group[i];


If the items belong to different groups, insert:
Group[b] → Group[i]


At this point, both graphs are completely constructed.

8. Topological sorting function
static bool topo(
    int N,
    const vector<int>& st,
    const vector<int>& adj,
    vector<int>& indeg,
    vector<int>& order
) {
    order.resize(N);

    int qh = 0, qt = 0;

    for (int i = 0; i < N; i++)
        if (indeg[i] == 0)
            order[qt++] = i;

    while (qh < qt) {
        int u = order[qh++];

        for (int e = st[u]; e < st[u + 1]; e++) {
            int v = adj[e];

            if (--indeg[v] == 0)
                order[qt++] = v;
        }
    }

    return qt == N;
}


This is Kahn's Algorithm, a queue-based algorithm for topological sorting.

It uses an array as a queue instead of queue<int>.
A. Function parameters
Parameter	Meaning
N	Number of nodes
st	CSR starting positions
adj	Flat adjacency array
indeg	Incoming-edge counts
order	Result of topological sorting

The same function works for both graphs.
B. Initialize the queue
order.resize(N);

int qh = 0, qt = 0;

for (int i = 0; i < N; i++)
    if (indeg[i] == 0)
        order[qt++] = i;


Here:
- qh = Queue head.
- qt = Queue tail.
All nodes with zero incoming dependencies can be processed immediately.

Instead of using a separate queue container, the order vector itself acts as the queue.

For example:
order = [0, 2, 4, ...]
qh = 0
qt = 3


The nodes are stored from index 0 to qt - 1.
C. Process the queue
while (qh < qt) {
    int u = order[qh++];


Take the next available node.

Then visit its outgoing neighbours:
for (int e = st[u]; e < st[u + 1]; e++) {
    int v = adj[e];

    if (--indeg[v] == 0)
        order[qt++] = v;
}


For every outgoing edge u → v:
1. Reduce the indegree of v.
2. If its indegree becomes zero, all its dependencies have been satisfied.
3. Add it to the queue.
D. Detect cycles
return qt == N;


If all N nodes were processed, there is no cycle.

If fewer than N nodes were processed, some nodes still have unresolved dependencies.

That means a cycle exists, so topological sorting is impossible.

9. Topologically sort the groups
vector<int> gorder, iorder;

if (!topo(G, gst, gadj, gin, gorder))
    return {};


We first sort the groups.

This determines the order in which complete group blocks must appear.

For example:
gorder = {1, 0, 3, 2};


This means:
Group 1 → Group 0 → Group 3 → Group 2


This ordering satisfies all dependencies between different groups.

If the group graph contains a cycle, we immediately return an empty vector.

10. Topologically sort all items globally
if (!topo(n, ist, iadj, iin, iorder))
    return {};


This is an important difference from the previous implementation.

Previously, we did something like:
for (int g : sortedGroups) {
    topoSort(itemsInsideGroup[g]);
}


That performs a separate topological sort for every group.

Your implementation performs just one topological sort for all items.

For example, suppose the global item ordering is:
iorder = {6, 5, 3, 2, 4, 1, 0, 7};


This ordering respects all item dependencies.

However, it might not keep the groups together.

For example:
Group 0: 6, 3, 4
Group 1: 5, 2
Group 2: 0
Group 3: 1
Group 4: 7


The global order is:
6, 5, 3, 2, 4, 1, 0, 7


Here, items belonging to Group 0 and Group 1 are interleaved.

That violates the contiguous-group requirement.

So how does your code fix this without losing dependency ordering?

That is where the final optimization comes in.

11. The clever part: Counting-sort-style grouping
vector<int> cnt(G, 0), off(G, 0);

for (int i = 0; i < n; i++)
    cnt[group[i]]++;


First, count how many items belong to each group.

For our example:
Group	Number of items
0	3
1	2
2	1
3	1
4	1

Next:
int s = 0;

for (int k = 0; k < G; k++) {
    int g = gorder[k];

    off[g] = s;
    s += cnt[g];
}


This calculates the starting position of every group in the final answer.

Suppose:
gorder = {1, 0, 3, 2, 4};


Then:
Group	Item count	Starting position
1	2	0
0	3	2
3	1	5
2	1	6
4	1	7

So the final answer is divided into blocks:
Positions 0–1: Group 1
Positions 2–4: Group 0
Position 5:    Group 3
Position 6:    Group 2
Position 7:    Group 4


Now comes the final loop:
vector<int> res(n);

for (int k = 0; k < n; k++) {
    int it = iorder[k];

    res[off[group[it]]++] = it;
}


Let's understand this with a concrete example.

Suppose:
iorder = {6, 5, 3, 2, 4, 1, 0, 7};


And the group order is:
gorder = {1, 0, 3, 2, 4};


Initially:
off[1] = 0;
off[0] = 2;
off[3] = 5;
off[2] = 6;
off[4] = 7;


Now process the global item ordering:
Item	Group	Position assigned
6	0	2
5	1	0
3	0	3
2	1	1
4	0	4
1	3	5
0	2	6
7	4	7

Final result:
res = {5, 2, 6, 3, 4, 1, 0, 7};


Notice two things:
1. All items belonging to the same group are together.
2. The relative order of items from the global topological sort is preserved within each group.
This is why the approach works.
11.1 Why does rearranging not break dependencies?
There are two cases.

Case 1: Two items belong to the same group.

Their dependency is represented in the item graph.

The global topological sort ensures that the predecessor appears before the dependent item.

Since the final rearrangement preserves the relative order of items belonging to the same group, this dependency remains satisfied.

Case 2: Two items belong to different groups.

Their dependency is represented in the group graph.

The group topological sort ensures that the predecessor's entire group appears before the dependent item's group.

Therefore, the dependency remains satisfied even after rearranging the items.

This is the central correctness argument.

---

---

*Generated by LeetSync v1.0.0 — 2026-12-03 10:57 UTC*