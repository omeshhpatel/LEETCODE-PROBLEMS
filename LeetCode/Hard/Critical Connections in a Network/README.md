# Critical Connections in a Network

| Field | Value |
|-------|-------|
| **Platform** | LeetCode |
| **Difficulty** | Hard |
| **Language** | cpp |
| **Solved On** | December 29, 2026 |
| **Link** | [View Problem](https://leetcode.com/problems/critical-connections-in-a-network/) |
| **Runtime** | 167 ms |
| **Memory** | 169 MB |

## Problem Description

<p>There are <code>n</code> servers numbered from <code>0</code> to <code>n - 1</code> connected by undirected server-to-server <code>connections</code> forming a network where <code>connections[i] = [a<sub>i</sub>, b<sub>i</sub>]</code> represents a connection between servers <code>a<sub>i</sub></code> and <code>b<sub>i</sub></code>. Any server can reach other servers directly or indirectly through the network.</p>

<p>A <em>critical connection</em> is a connection that, if removed, will make some servers unable to reach some other server.</p>

<p>Return all critical connections in the network in any order.</p>

<p>&nbsp;</p>
<p><span class="float-right -my-0.5 ml-2 inline-flex select-none items-center" data-example-lang-controls=""><span role="group" class="inline-flex h-6 items-center rounded-sd-md bg-sd-muted p-0.5" data-example-lang-toggle=""><button type="button" aria-pressed="true" class="h-5 max-w-[10rem] truncate whitespace-nowrap rounded-sd-sm border px-2 text-xs font-normal leading-none border-sd-border bg-sd-background text-sd-foreground">Original</button><button type="button" aria-pressed="false" class="h-5 max-w-[10rem] truncate whitespace-nowrap rounded-sd-sm border px-2 text-xs font-normal leading-none border-transparent text-sd-muted-foreground hover:text-sd-foreground">C++</button></span></span><strong class="example">Example 1:</strong></p>
<img alt="" src="https://assets.leetcode.com/uploads/2019/09/03/1537_ex1_2.png" style="width: 198px; height: 248px;">
<pre><strong>Input:</strong> n = 4, connections = [[0,1],[1,2],[2,0],[1,3]]
<strong>Output:</strong> [[1,3]]
<strong>Explanation:</strong> [[3,1]] is also accepted.
</pre>

<p><strong class="example">Example 2:</strong></p>

<pre><strong>Input:</strong> n = 2, connections = [[0,1]]
<strong>Output:</strong> [[0,1]]
</pre>

<p>&nbsp;</p>
<p><strong>Constraints:</strong></p>

<ul>
	<li><code>2 &lt;= n &lt;= 10<sup>5</sup></code></li>
	<li><code>n - 1 &lt;= connections.length &lt;= 10<sup>5</sup></code></li>
	<li><code>0 &lt;= a<sub>i</sub>, b<sub>i</sub> &lt;= n - 1</code></li>
	<li><code>a<sub>i</sub> != b<sub>i</sub></code></li>
	<li>There are no repeated connections.</li>
</ul>


##  Top Community Optimal Approach

<details>
<summary>Click to expand</summary>

**Title**: C++ solution finding bridges
**Author**: [@Leodicap99](https://leetcode.com/Leodicap99/)
**Upvotes**: 64 👍
**Link**: [View Original Post](https://leetcode.com/problems/critical-connections-in-a-network/solutions/634999/)

---

```
The problem simply asks us to find the bridges in the graph.
Lets take an example of the following graph:-

   0------1 
   |       \\ 
   |        \\
   |         \\
   |          \\
   5----3-------2
        |
        |
        4

A bridge is simply an edge in an undirected connected graph reoving which disconnects the graph.
To find all the bridges in the graph we perform a dfs to visit each node.
While we visit each node we assign two values to it id number and lowlink number.

Id number - Denotes the time at which the node is visited.
Lowlink number - Denotes whether there is other early node(based on id number) that can be visited by that node.



(id=1,
 lowlink=1)
   |       
   0------1  
   |       \\ 
   |        \\
   |         \\
   |          \\
   5----3-------2
        |
        |
        4

(id=1,
 lowlink=1)
   |       
   0------1  <----(id=2,lowlink=2)
   |       \\ 
   |        \\
   |         \\
   |          \\
   5----3-------2
        |
        |
        4

 (id=1,
 lowlink=1)
   |       
   0------1  <----(id=2,lowlink=2)
   |       \\ 
   |        \\
   |         \\
   |          \\
   5----3-------2 <----(id=3,lowlink=3)
        |
        |
        4

 (id=1,
 lowlink=1)
   |       
   0------1  <----(id=2,lowlink=2)
   |       \\ 
   |        \\
   |         \\
   |(id=4,ll=4)\\
   5----3-------2 <----(id=3,lowlink=3)
        |
        |
        4


   (id=1,
 lowlink=1)
   |       
   0------1  <----(id=2,lowlink=2)
   |       \\ 
   |        \\
   |         \\
   |(id=4,ll=4)\\
   5----3-------2 <----(id=3,lowlink=3)
        |
        |
        4
        |
   (id=5,lowlink=5)  

Since there are no unvisited nodes to node 4 we have to check 2 things while cosidering 3(parent) and 4(node):-

1. Compare the lowlink values of 3 and 4 and assign the minimum value to 3(Since the low value of 3 and 4 minimum is 3 we dont do anything).

Why did we do this?
We needed to compare the lowlink values of both nodes to update the information of nodes 3s connectivity to the earliest node possible.

2. We compare the lowlink value of 4 and id value of 3.This will decide whether this edge is a bridge or not.
As the id value of 3 is lesser than the lowlink value of 4 we can safely say that node 4 has no connections with nodes which where made at earlier time.
Thus 3-4 is a bridge.

Note that 1 and 2 are if else cases if low[node]<=low[neighbor] then perform 1
else perform 2

                             (id=1,
                              lowlink=1)
                                 |       
                                 0------1  <----(id=2,lowlink=2)
                                 |       \\ 
                                 |        \\
                                 |         \\
                                 |(id=4,ll=4)\\
          (id=6,lowlink=6)--->   5----3-------2 <----(id=3,lowlink=3)
                                      |
                                      |
                                      4
                                      |
                            (id=5,lowlink=5)  

Then perform the same operations with the other nodes.



class Solution {
public:
    vector<vector<int>> ans;
    vector<vector<int>> graph;
    vector<int> id;
    vector<int> lowlink;
    vector<bool> vis;
    int time=0;
    void dfs(int node,int parent)
    {
        id[node]=lowlink[node]=time++;
        vis[node]=true;
        for(int &x:graph[node])
        {
            if(parent==x)continue;
            if(vis[x]==false)
            {
                dfs(x,node);
                lowlink[node]=min(lowlink[node],lowlink[x]);
                if(id[node]<lowlink[x])
                    ans.push_back({node,x});
            }
            else 
                lowlink[node]=min(lowlink[node],id[x]);
        }
    }
    vector<vector<int>> criticalConnections(int n, vector<vector<int>>& connections) {
        graph.resize(n);
        vis.resize(n,false);
        lowlink.resize(n,0);
        id.resize(n,0);
        for(auto &x:connections)
        {
            graph[x[0]].push_back(x[1]);
            graph[x[1]].push_back(x[0]);
        }
        for(int i=0;i<n;i++)
        {
            if(vis[i]==false)
                dfs(i,i);
        }
        return ans;
    }
};
```

</details>
