#include"seggment_tree.h"
#include<vector>

template<typename T, typename MergeFunc> 
class HLD{
public:

    explicit HLD(std::vector<std::vector<int>>& adj, const std::vector<T>& values, int root): 
    adj(adj), n(adj.size()), parent(n), depth(n), size(n), heavy(n), head(n), segg_pos(n)
    {
        dfs_size(root, -1, 0);
        dfs_decompose(root, root, 0);

        std::vector<T> base(n);
        for(int i=0;i<segg_pos.size();i++) base[segg_pos[i]] = values[i];
        seggtree.init(base);
    }


private:

void dfs_size(int node, int p, int curr_depth)
{   
    int sz = 1;    
    depth[node] = curr_depth;
    parent[node] = p;
    heavy[node] = -1;
    int heaviest_child = 0;
    for(auto edge: adj[node])
    {
        if(edge == p) continue;

        dfs_size(edge, node, curr_depth+1);
        sz += size[edge];
        if(size[edge] > heaviest_child){
            heavy[node] = edge;
            heaviest_child = size[edge];
        }
    }

    size[node] = sz;
}

void dfs_decompose(int node, int top, int index)
{
    head[node] = top;
    segg_pos[node] = index++; 
    int heavy_child = heavy[node];
    if(heavy_child!=-1)
        dfs_decompose(heavy_child, top, index);

    for(auto edge: adj[node]){
        if(parent[edge] == edge) continue;
        if(edge == heavy_child) continue;
        dfs_decompose(edge, edge, index);
    }
    
}


    int n;
    std::vector<int> parent, depth, size, heavy, head, segg_pos;
    std::vector<std::vector<int>> adj;

    SeggmentTree<T,MergeFunc> seggtree;
};