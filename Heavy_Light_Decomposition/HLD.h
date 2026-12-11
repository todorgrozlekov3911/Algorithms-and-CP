#include"seggment_tree.h"
#include<vector>
#include<utility>

template<typename T, typename MergeFunc> 
class HLD{
public:

    explicit HLD(const std::vector<std::vector<int>>& adj, const std::vector<T>& values, int root): 
    adj(adj), n(adj.size()), parent(n), depth(n), size(n), heavy(n), head(n), segg_pos(n)
    {
        dfs_size(root, -1, 0);
        dfs_decompose(root, root);

        std::vector<T> base(n);
        for(int i=0;i<segg_pos.size();i++) base[segg_pos[i]] = values[i];
        seggtree.init(base);
    }
    T query_node(int u) const
    {
        int pos = segg_pos[u];
        return seggtree.query(pos, pos);
    }

    void update_node(int u, const T& new_val)
    {
        seggtree.update(segg_pos[u], new_val);
    }

    T query_path(int u, int v) const
    {
        T curr = MergeFunc::dummy;

        while(head[u] != head[v])
        {
            if(depth[head[u]] < depth[head[v]]) std::swap(u,v);

           curr = MergeFunc{}(curr, seggtree.query(segg_pos[head[u]], segg_pos[u]));
            u = parent[head[u]];
        }
        if(depth[u] > depth[v]) std::swap(u,v);
        return MergeFunc{}(curr, seggtree.query(segg_pos[u], segg_pos[v]));

    }

    void update_path(int u, int v, const T& new_val)
    {

        while(head[u] != head[v])
        {
            if(depth[head[u]] < depth[head[v]]) std::swap(u,v);

            seggtree.update(segg_pos[head[u]], segg_pos[u], new_val);
            u = parent[head[u]];
        }
        if(depth[u] > depth[v]) std::swap(u,v);
        seggtree.update(segg_pos[u], segg_pos[v], new_val);

    }

    T query_subtree(int u) const
    {
        return seggtree.query(segg_pos[u], segg_pos[u]+size[u]-1);
    }

    void update_subtree(int u, const T& new_val)
    {
        seggtree.update(segg_pos[u], segg_pos[u]+size[u]-1, new_val);
    }

    int lca(int v, int u)
{
    while(head[v] != head[u])
    {
        if(depth[head[v]] < depth[head[u]]) std::swap(v,u);
        v = parent[head[v]];
    }

    return depth[v] < depth[u] ? v : u ;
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

void dfs_decompose(int node, int top)
{
    head[node] = top;
    segg_pos[node] = id++; 
    int heavy_child = heavy[node];
    if(heavy_child!=-1)
        dfs_decompose(heavy_child, top);

    for(auto edge: adj[node]){
        if(parent[node] == edge) continue;
        if(edge == heavy_child) continue;
        dfs_decompose(edge, edge);
    }
    
}



    int n;
    int id = 0;
    std::vector<int> parent, depth, size, heavy, head, segg_pos;
    std::vector<std::vector<int>> adj;

    SeggmentTree<T,MergeFunc> seggtree;
};