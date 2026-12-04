# Final Project Design Log
**Author:** Sam Bogomolov · **P2 code used:** instructor reference · **P3 code used:** instructor reference
**Tools used:** Claude and Copilot were used to identify sources of compilation errors that occured when writing tests, as well as for learning
about libraries such as \<random\> and library modules such as std::chrono.

## 1. LRU cache: why get and put are O(1)
get() on a middle node:  P->next = N;  N->prev = P;  X->prev = nullptr;  X->next = H;  H->prev = X;  head_ = X;
put() that evicts: victim = tail_;  tail_ = victim->prev;  tail_->next = nullptr; node->next = head_;  head_->prev = node;  head_ = node;
In an LRU cache, get() and put() are O(1) because the cache's function is to have the most recently used item on the front of the cache.
For get(), the LRU cache can find the node quickly using a hash map (O(1) time), and then the only operation is to remove the node and 
insert it at the front of the list (also O(1)). For put() calls that evict nodes (meaning the LRU is at capacity), the LRU node is removed from
the cache and the new item is inserted at the front (both O(1)). Because all operations in the get() and put() functions are O(1), the functions must
be as well.

## 2. Heap and top_k
top_k is O(n log k) because it is a bounded heap of size k, and after the heap is full, all new additions are O(log k) each.
Additions are O(log k) each because sift_up and sift_down are O(log k), and the item at the top of the heap can be kicked out in O(1). If the item
is not removed, just the top() check is O(1). The last step is to iterate through an array of size n, which can be done in O(n) time. 
Mutliplying the two time complexities  gives O(n log k). The tests results from sorting for top 10 elements using top_k and std::sort 
from an array of 100,000 elements are below:
top_k: 7 ms
std::sort: 70 ms
[PASS] heap_top_k_timing
std::sort is much slower here because n is much greater than k, and std::sort is O(n log n).

## 3. BST height
Ordered Height: 1000
Shuffled Height: 22
[PASS] bst_printed
Above are the printed heights for a BST created using the nodes 1-1000 in-order (top) vs shuffled (bottom). The height is much improved (lower height
means faster lookups and thus is faster for other functions requiring lookups) on the shuffled input. In-order ids degenerate the tree because BSTs are
created from ids in ascending order, which always fall to the right of all previous values in the tree. Shuffled values, on the other hand, are very
likely to fall into a range between the highest and lowest value of the current tree. When calling find() on a BST made with ordered values, the function take O(n)
time to lookup a node, as the BST essentially functions like a linked list. In order to fix this, a self-balancing tree (such as an AVL tree) should be used.
On insertion and removal, an AVL tree will perform rotations to rearrange the tree and keep the height of the root to a minimum, maintaining a height of O(log n) and thus 
find() is O(log n). 

## 4. Three colors in DFS
In this DFS, gray and black nodes must be different because gray nodes are on the current path but not completely visited, whereas black nodes are completely visited
(all neighbors distances have been calculated from this node). Assume the following edge list for a directed graph: (1, 2) (1, 3), (3, 2). For a DFS starting from node 1, the search
could look like the following: 1 -> 2, after which 2 is visited, then 1 -> 3 -> 2. In a visited/not-visited graph, this would report a cycle because node 2 is stored as visited, even though
there is no real cycle. A 3 color DFS avoids this because B would become black when it was visited, and black nodes are skipped in the cycle check.

## 5. Inverted index vs. linear scan
Below is the timing table for an inverted index vs. linear scan on 100, 1000, and 5000 documents with query "alpha gamma". This query matches what was indexed in every document: "alpha beta gamme delta", so it 
showcases performance in the worst-case. The trend shows that the index and linear search both are roughly O(n) as they grow proportionally to the document number. The inverted indexes scale 
much better, though, because it has a substantially faster query at each dataset size.

| documents | index (ms/query) | linear (ms/query) |
|---|---|---|
| 100 | 0.158 | 1.160 |
| 1,000 | 1.365 | 10.652 |
| 5,000 | 6.534 | 53.575 |

## 6. Threat model

The default policy chain defends against obviously dangerous shell commands by restricting keywords such as "rm -rf", as well as applying rate limits.
What the policy does not defend against, though, are commands like python3, which allow arbitrary code to be run. Even though these keywords trigger a confirmation prompt,
a user can run any python script they want using this command and could therefore implement a malicious script that runs on the shell.

## 7. What I would design differently

The two tables (required_by_ and requires_) used for DepGraph have to stay in sync at all times, and realistically this entire set of information could be stored in one data structure.
An alternative would be to store one table and build a reverse lookup using the dependents() function. This uses less memory and is simpler to keep correct, but is slower on each function call.
Further testing would need to be done to see if this strategy provides any real benefits for data sets with specific constraints (such as wide and short graphs).
