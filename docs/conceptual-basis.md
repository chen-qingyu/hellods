# 数据结构的概念基

HelloDS 的设计参考。用来回答“一个数据结构在选什么、维持什么、怎么定位、放在哪里、代价如何”，帮助分类、教学、选型和发现结构缺口。

> 范围：单线程、原地可变、精确，且主操作以已有元素（或元素子集）为直接选取目标。范围外的扩展见第 5.4 节。
> 性质：第 5 节给出相对最小性与构造性完备性的口径；本文不是对一切可能坐标体系的绝对定理。
> 口径：表格描述主结构；辅助结构记 `aux`；代价画像 `C` 见第 7 节。

## 1. 模型

具体结构分成 ADT 与实现两层，并带三个注解：

| 层 | 记号 | 回答的问题 |
| --- | --- | --- |
| ADT | `S` | 保存什么状态 |
| ADT | `O` | 提供哪些主操作 |
| ADT | `Q` | 主操作从状态中选出哪个已有元素 |
| 实现 | `Γ` | 更新后必须维持哪些元素关系（集合） |
| 实现 | `Λ = (W, κ)` | 凭什么局部定位，以及如何维持这个见证 |
| 实现注解 | `E` | 对象和见证如何落入存储 |
| 观察注解 | `I` | 迭代器提供的遍历与访问视图 |
| 代价注解 | `C` | 时间、空间、局部性与退化模式 |

记 `A = (S, O, Q)`（ADT）、`Impl = (Γ, Λ)`（实现）、`E/I/C` 为注解；三条主轴是 `Q`、`Γ`、`Λ`，可写作 `B(D) = <Q, Γ, Λ | E, I, C>`。`E` 是实现注解，不构成第四条主轴。

### 1.1 口径

- `Q` 只统计**主操作对已有元素的选取律**。插入位置属于 `O`；遍历和迭代器属于 `I`。
- `Q` 取最小生成集：强律吸收弱律，例如 `Rank` 覆盖 `End`，`Order` 覆盖 `Key-equal` 和 `Extremal`。
- 元素/顶点标签到内部索引的匹配如果由辅助结构完成，记为 `aux`，不算 `Q`。
- `Γ` 是集合；它记录表示不变量维持的关系，即使当前接口没有直接暴露。若某种关系是 ADT 合同本身（如 Set 的成员唯一性、Map 的 key→value 绑定），则属于 `S`，不重复进入 `Γ`。`Flat` 表示空集。
- `W` 可以按 Q 分别记录（如 `Rank → Address, Key-equal → Cursor`），也可以写成链；`κ = (shape, policy)` 分别描述结构正则与维护策略，可以为空。
- 容量增长、哈希探测/再哈希、邻接数组排序属于实现细节或 `C`，不进入 `κ`。
- `E` 只描述存储布局；复合主结构用 `Composite`，辅助结构放 `aux`。

## 2. Q：可观察选择律

| 标签 | 选中的对象 | 说明 |
| --- | --- | --- |
| `Rank` | 按秩、位置或子区间选取 | 有 `Rank` 时不再重复 `End` |
| `End(front/back/top)` | 按指定端点读取或删除 | 端点参数化；插入的另一端不算 Q |
| `Key-equal` | 按键或元素值的相等性选取 | 集合/映射/序列中的成员或元素 |
| `Order` | 按全序导航：前驱/后继/排名/区间 | 比 `Key-equal` 强；包含极值选择 |
| `Extremal` | 只按比较器选当前极值 | 不承诺完整顺序导航 |
| `Prefix` | 按前缀/路径相容选取 | |
| `Representative` | 按等价类或连通分量的代表选取 | |
| `Adjacency` | 按邻接关系选取邻居或边 | 顶点标签到索引的映射不算 Q |
| `Region` | 按空间区域、包含或交叠选取 | |

说明：

1. **Stack** 的 Q 是 `End(back/top)`；**Queue** 是 `End(front)`；**Deque** 是 `End(front), End(back)`。三者不再因为共用 `Endpoint` 而完全重合；插入端（push/enqueue）留给 `O`。
2. **Tree/TreeSet/TreeMap** 的有序遍历、堆的排序快照、`ArrayDeque` 的随机访问迭代器都记在 `I`，不把 Q 膨胀成“所有可派生能力”。
3. HelloDS 当前没有暴露前驱/后继/排名/区间的 `Order` 主操作；将来若增加这类 API，Q 应改为 `Order`，不再重复 `Key-equal`/`Extremal`。
4. `Extremal` 与 `Order` 仍保留区分：堆只有极值保证；有序数组/平衡树若同时提供完整顺序导航，才用 `Order`。

## 3. Γ：保持组织律

| 标签 | 含义 |
| --- | --- |
| `Flat` | 空集：除 ADT 自身语义外没有额外组织关系 |
| `Sequence-order` | 元素构成有秩的线性序列 |
| `Total-order` | 元素或键纳入同一个全序 |
| `Partial-order` | 只维持局部偏序，例如堆序 |
| `Equivalence-partition` | 元素被划分为若干不交等价类 |
| `Prefix-partition` | 键空间按前缀逐层分解 |
| `Spatial-partition` | 空间域按区间、超平面或象限递归分解 |
| `Adjacency-relation` | 对象之间的邻接关系被显式维持 |

Γ 可以多选；例如有序集合的唯一性在 ADT 层，Γ 只写 `{Total-order}`。

## 4. Λ：定位见证与维持

### 4.1 见证类型 W

| W | 局部定位依据 |
| --- | --- |
| `Address` | 地址、偏移、下标或已保存的端点指针直接到达 |
| `Cursor` | 沿线性前驱/后继逐步逼近 |
| `Comparison` | 一串比较决策导向目标 |
| `Heap` | 由父子局部关系上滤/下滤 |
| `Hash` | 先映到槽或桶，再确认 |
| `Prefix` | 由字符、比特或片段路径导向 |
| `Representative` | 代表元链或压缩路径 |
| `Expansion` | 邻接展开、边表或邻域句柄 |
| `Region` | 空间切分路径或区域相交规则 |
| `Skip` | 多层稀疏索引逼近 |

### 4.2 维持策略 κ

| 类别 | 取值 | 作用 |
| --- | --- | --- |
| shape | `complete` | 数组下标与父子位置对应 |
| shape | `height-bound` | 高度/平衡上界 |
| shape | `multiway` | 多叉节点 |
| shape | `high-fanout` | 大扇出节点 |
| shape | `multi-level` | 多层索引 |
| shape | `compressed` | 压缩无分支路径 |
| policy | `rebalance` | 旋转、重着色等恢复平衡 |
| policy | `split/merge` | 节点的分裂与合并 |
| policy | `self-adjusting` | 访问或合并时改变形状 |
| policy | `two-pass pairing` | 两趟配对合并 |
| policy | `randomized-levels` | 随机层级 |
| policy | `randomized-priority` | 随机优先级 |
| policy | `union-by-rank` / `path-compression` | 并查集维护代表元路径 |
| policy | `spatial split` | 按轴或象限切分空间 |

## 5. 最小性与完备性

### 5.1 比较口径

“最小”和“完备”只有在比较对象和等价口径明确后才有意义。本文不试图给所有可能的数据结构规定唯一的数学指纹；本文关心的是单线程、可变、精确的结构在三个问题上的差异：选什么（`Q`）、维持什么（`Γ`）、怎么定位（`Λ`）。`E`、`I`、`C` 是实现、观察和代价注解。

需要说明的是，这里的“基”不是线性代数或信息论意义上的极小生成元，而是三个不可互相替代的解释问题；三条主轴不构成可自由取值的笛卡尔积，也不存在把一切结构唯一嵌入其中的要求。

下文的“最小性”只声称：在本文关心的区分下，`Q`、`Γ`、`Λ` 不能互相替代；固定其余主轴和 `E`，删掉其中一条，就会把本文认为不同的结构压进同一描述。它不是对所有可能坐标体系的排除。完备性同样分两层：三条主轴是否总能被定义，以及当前标签表是否已经穷尽。

### 5.2 三条主轴的分离见证

| 去掉的轴 | 保持相同的轴 | 结构对 | 剩下的差异 |
| --- | --- | --- | --- |
| `Q` | `Γ`、`Λ`、`E` | `ArrayStack` / `ArrayQueue` | `Q`：top / front |
| `Γ` | `Q`、`Λ`、`E` | 线性扫描数组集合：任意序 / 保持全序（理论对） | `Γ`：`Flat` / `Total-order` |
| `Λ` | `Q`、`Γ`、`E` | `TreeSet` / `SkipListSet` | `W`：`Comparison` / `Skip` |

- **`Q`**：`ArrayStack` 与 `ArrayQueue` 都是连续存储、`Sequence-order`、端点 `Address`；差异在于契约的操作集不同，`Q` 是 `O` 的选择投影。`O` 始终是 ADT 上下文，`Q` 不单独承担区分全部 ADT 的责任。
- **`Γ`**：两个集合数组都暴露 `Key-equal` 查找，并用线性扫描（`Cursor`）实现；一个只维持成员关系，另一个额外维持全序。这个反例不在 HelloDS 内，只说明 `Γ` 不能由 `Q`、`Λ`、`E` 推出；`I`、`C` 可以随之不同，但它们本来就是注解。
- **`Λ`**：`TreeSet` 与 `SkipListSet` 都能按键查找、维持全序、使用链式节点；前者以比较路径定位，后者以多层稀疏索引定位。只凭 `Q`、`Γ`、`E` 无法描述。

注解同样有各自的独立变化：`LinkedList` 与 `SinglyLinkedList` 在 `Q`/`Γ`/`W`/`E` 上相同，只有迭代器方向不同（`I`）；同一选择/组织/定位语义的树可以用链式节点或数组布局（`E`，理论实现）；同一结构的不同常数/缓存实现改变 `C`。它们回答的是“怎么观察/怎么存放/多贵”，而不是“选什么/维持什么/怎么定位”，所以不进入三条主轴。

正交不等于自由组合。`Order` 通常要求 `Total-order`，`Extremal` 配 `Heap` 见证通常对应 `Partial-order`；这些是语义约束，不能把词表当作笛卡尔积。

### 5.3 构造性完备

给定一个范围内的实现 `D`，坐标可以按以下方式构造：

1. 从 `S`、`O` 的主操作取选择律并求最小生成集，得 `Q`；
2. 从表示的合法不变量取元素关系集合，得 `Γ`；
3. 从主操作的局部实现取定位见证与维持策略，得 `W`、`κ`；
4. 记录 `E`、`I`、`C`。

这是定义层面的构造说明：只要 `D` 属于本文范围，三个问题都有答案。它不是对所有可能实现的形式化表示定理，也不保证当前标签表已经穷尽。

### 5.4 开放边界

当前标签表的完备性仍是开放的。遇到不能归类的结构，应先判断它是否属于本文范围；属于范围时优先尝试拆分/组合已有标签，再考虑增加词条。新增词条只扩展词表，不改变 `Q`、`Γ`、`Λ` 三条主轴。

本文范围是单线程、原地可变、精确、以已有元素（或元素子集）为直接选取目标的结构。区间聚合、概率型结构、最近邻、带辅助统计量的查询，以及并发、持久化、事务等，需要扩展词表或注解，或另行讨论；具体候选见第 11 节。

因此，本文给出的是相对最小性（分离见证）与定义层面的构造性完备，不是“任何分类学都只有三个维度”的绝对定理。后者至少还需要形式化结构宇宙、等价关系和“维度”本身。

换句话说：对“三条主轴是否不可替代”，本文给出相对分离论证；对“轴层面的坐标是否总能定义”，本文给出构造方式；对“当前标签表是否覆盖所有结构”，本文的回答是**尚未证明，且词表保持开放**。

## 6. E：具身方式

| E | 含义 | HelloDS 对应 |
| --- | --- | --- |
| `Contiguous(flat)` | 一维连续数组 | ArrayList、BinaryHeap |
| `Contiguous(ring)` | 环形缓冲区 | ArrayQueue、ArrayDeque |
| `Contiguous(slots)` | 连续槽位 | HashMap、HashSet |
| `Contiguous(2D flat)` | 一维扁平数组按二维下标寻址 | MatrixGraph |
| `Contiguous(nested)` | 数组套数组 | ListGraph 的邻接表 |
| `Linked(nodes)` | 显式节点指针 | 树、PairingHeap、SkewHeap、链表族 |
| `Paged` | 分页块 | 供 B 树等未来结构使用 |

`Matrix`、`Bucketed` 不再作为顶层 E：矩阵是带二维寻址的连续布局，槽/桶是寻址或组织细节；`Hybrid` 改为 `Composite`/`aux` 显式表达。

## 7. C：复杂度画像

`C` 记录时间、空间、局部性与退化模式。这里记录时间复杂度；空间、局部性与退化模式留在具体实现和测试记录中。

### List

|                    | `operator[]`     | `append`  | `insert` | `remove` |
| ------------------ | ---------------- | --------- | -------- | -------- |
| `ArrayList`        | O(1)             | O(1) 摊还 | O(N)     | O(N)     |
| `LinkedList`       | O(N)<sup>†</sup> | O(1)      | O(N)     | O(N)     |
| `SinglyLinkedList` | O(N)             | O(1)      | O(N)     | O(N)     |

<sup>†</sup> 带最近访问缓存：顺序访问摊还 O(1)，随机访问 O(N)

### Stack

|               | `push`    | `pop` | `top` |
| ------------- | --------- | ----- | ----- |
| `ArrayStack`  | O(1) 摊还 | O(1)  | O(1)  |
| `LinkedStack` | O(1)      | O(1)  | O(1)  |

### Queue

|               | `enqueue` | `dequeue` | `front` |
| ------------- | --------- | --------- | ------- |
| `ArrayQueue`  | O(1) 摊还 | O(1)      | O(1)    |
| `LinkedQueue` | O(1)      | O(1)      | O(1)    |

### Deque

|               | `push_front` | `push_back` | `pop_front` | `pop_back` |
| ------------- | ------------ | ----------- | ----------- | ---------- |
| `ArrayDeque`  | O(1) 摊还    | O(1) 摊还   | O(1)        | O(1)       |
| `LinkedDeque` | O(1)         | O(1)        | O(1)        | O(1)       |

### Heap

|               | `peek` | `push`        | `pop`         | `meld`        |
| ------------- | ------ | ------------- | ------------- | ------------- |
| `BinaryHeap`  | O(1)   | O(log N)      | O(log N)      | O(N log N)    |
| `PairingHeap` | O(1)   | O(1) 摊还     | O(log N) 摊还 | O(1)          |
| `SkewHeap`    | O(1)   | O(log N) 摊还 | O(log N) 摊还 | O(log N) 摊还 |

### Tree

|                    | `find`        | `insert`      | `remove`      |
| ------------------ | ------------- | ------------- | ------------- |
| `BinarySearchTree` | O(log N) 平均 | O(log N) 平均 | O(log N) 平均 |
| `AVLTree`          | O(log N)      | O(log N)      | O(log N)      |
| `RedBlackTree`     | O(log N)      | O(log N)      | O(log N)      |
| `SplayTree`        | O(log N) 摊还 | O(log N) 摊还 | O(log N) 摊还 |

### Set

|               | `find`        | `insert`      | `remove`      |
| ------------- | ------------- | ------------- | ------------- |
| `HashSet`     | O(1) 平均     | O(1) 平均     | O(1) 平均     |
| `TreeSet`     | O(log N)      | O(log N)      | O(log N)      |
| `SkipListSet` | O(log N) 期望 | O(log N) 期望 | O(log N) 期望 |

### Map

|           | `find`    | `insert`  | `remove`  | `operator[]` |
| --------- | --------- | --------- | --------- | ------------ |
| `HashMap` | O(1) 平均 | O(1) 平均 | O(1) 平均 | O(1) 平均    |
| `TreeMap` | O(log N)  | O(log N)  | O(log N)  | O(log N)     |

### Graph

|               | `link` / `unlink` | `distance` | DFS / BFS        | `dijkstra`       |
| ------------- | ----------------- | ---------- | ---------------- | ---------------- |
| `MatrixGraph` | O(1)              | O(1)       | O(V<sup>2</sup>) | O(V<sup>2</sup>) |
| `ListGraph`   | O(V)              | O(V)       | O(V + E)         | O((V + E) log V) |

### DisjointSet

|             | `find`  | `unite` | `is_connected` |
| ----------- | ------- | ------- | -------------- |
| `UnionFind` | O(α(N)) | O(α(N)) | O(α(N))        |

### 说明

- **记号**：`N` 表示输入数据规模，图论中 `V` 表示顶点数，`E` 表示边数。
- **摊还**：单次操作可能较慢（如触发了扩容），但多次操作的平均代价为该复杂度。
- **平均**：输入分布理想情况下的期望复杂度。比如，对散列表指哈希均匀分布；对 BST 指随机插入。
- **链式实现**的常数时间通常高于数组实现（指针间接访问、缓存不友好），同一复杂度的链式实际运行时间可能更长。

## 8. HelloDS 映射（24 个实现）

缩写：`Seq=Sequence-order`，`Total=Total-order`，`Partial=Partial-order`，`Partition=Equivalence-partition`，`Key-eq=Key-equal`。`I` 是迭代器视图，`aux` 是辅助结构。

| 接口 | 实现 | Q | Γ | W | κ | E | I / aux / 备注 |
| --- | --- | --- | --- | --- | --- | --- | --- |
| List | ArrayList | Rank, Key-eq | Seq | Rank → Address, Key-eq → Cursor | — | Contiguous(flat) | I：随机访问 |
| List | LinkedList | Rank, Key-eq | Seq | Cursor | — | Linked(nodes) | I：双向 |
| List | SinglyLinkedList | Rank, Key-eq | Seq | Cursor（只能前进） | — | Linked(nodes) | I：单向 |
| Stack | ArrayStack | End(back/top) | Seq | Address | — | Contiguous(flat) | I：底→顶双向；包装 ArrayList |
| Stack | LinkedStack | End(back/top) | Seq | Address | — | Linked(nodes) | I：底→顶双向；包装 LinkedList |
| Queue | ArrayQueue | End(front) | Seq | Address | — | Contiguous(ring) | I：头→尾双向；包装 ArrayDeque |
| Queue | LinkedQueue | End(front) | Seq | Address | — | Linked(nodes) | I：头→尾双向；包装 LinkedList |
| Deque | ArrayDeque | End(front), End(back) | Seq | Address | — | Contiguous(ring) | I：前→后，随机访问 |
| Deque | LinkedDeque | End(front), End(back) | Seq | Address | — | Linked(nodes) | I：前→后双向；包装 LinkedList |
| Heap | BinaryHeap | Extremal | Partial | Heap | shape: complete | Contiguous(flat) | I：按 Cmp 排序的快照 |
| Heap | PairingHeap | Extremal | Partial | Heap | shape: multiway；policy: two-pass pairing | Linked(nodes) | I：按 Cmp 排序的快照 |
| Heap | SkewHeap | Extremal | Partial | Heap | policy: self-adjusting | Linked(nodes) | I：按 Cmp 排序的快照 |
| Tree | BinarySearchTree | Key-eq, Extremal | Total | Comparison | — | Linked(nodes) | I：中序双向；支持前/中/后/层序遍历 |
| Tree | AVLTree | Key-eq, Extremal | Total | Comparison | shape: height-bound；policy: rebalance | Linked(nodes) | 同上；具体平衡规则见实现 |
| Tree | RedBlackTree | Key-eq, Extremal | Total | Comparison | shape: height-bound；policy: rebalance | Linked(nodes) | 同上；具体平衡规则见实现 |
| Tree | SplayTree | Key-eq, Extremal | Total | Comparison | policy: self-adjusting | Linked(nodes) | 同上 |
| Set | HashSet | Key-eq | Flat | Hash | — | Contiguous(slots) | I：槽位序（不稳定）；包装 HashMap |
| Set | TreeSet | Key-eq | Total | Comparison | shape: height-bound；policy: rebalance | Linked(nodes) | I：中序升序；包装 RedBlackTree |
| Set | SkipListSet | Key-eq | Total | Skip | shape: multi-level；policy: randomized-levels | Linked(nodes) | I：升序 |
| Map | HashMap | Key-eq | Flat | Hash | — | Contiguous(slots) | I：槽位序（不稳定） |
| Map | TreeMap | Key-eq | Total | Comparison | shape: height-bound；policy: rebalance | Linked(nodes) | I：中序升序；包装 RedBlackTree |
| Graph | MatrixGraph | Adjacency | Adjacency-relation | Address | — | Contiguous(2D flat) | I：顶点插入序；aux：HashMap<V,int> + ArrayList<V> |
| Graph | ListGraph | Adjacency | Adjacency-relation | Expansion | — | Contiguous(nested) | I：顶点插入序；aux：HashMap<V,int> + ArrayList<V> |
| DisjointSet | UnionFind | Representative | Partition | Representative | policy: union-by-rank + path-compression | Contiguous(parallel arrays) | I：无；aux：HashMap<T,int> |

补充：

- **Map 的 key→value 绑定**在 ADT 状态语义中，不进入 Γ；因此 HashMap/HashSet 的 Γ 都是 `Flat`，TreeMap/TreeSet 都是 `Total`。
- **List 的 `find`** 按元素值相等选已有元素，属于 `Key-equal`；ArrayList 的 `Rank` 走 `Address`，`find` 走线性 `Cursor`。
- **Graph 的边权重和图算法**（Dijkstra/BFS/DFS）属于状态数据和算法层，不在 Q/Γ 中；算法内部使用的 BinaryHeap/ArrayQueue 不计入图结构坐标。
- **TreeSet/TreeMap 的默认实现是 RedBlackTree**；若更改模板参数，κ/W 应随底层树改变。
- **AVL 与红黑树的 shape/policy 同属 `height-bound`/`rebalance`**；具体平衡规则不同，留在实现与 C 中，不继续细分 κ。
- **ListGraph 的邻接边按内部顶点索引排序**，这是实现细节，不额外增加 Γ。
- **C**：见第 7 节；本表不重复记录代价。

## 9. 新结构如何填写

1. 写清 `S` 和 `O`。`O` 中的主操作分别选什么已有元素？
2. 用 Q 表写出最小选择集。插入位置、遍历、迭代器是否被误算进 Q？
3. 更新后必须保持哪些 `Γ`？哪些是 ADT 状态语义（如唯一性、key→value 绑定），不应重复？
4. 语义目标如何局部到达（`W`）？形状/维护策略（`κ`）是什么？是否为空？
5. 主结构 `E` 是什么？哪些是 `aux`？
6. 代价 `C` 是否有可复现的测量或测试兜底？

## 10. 扩展参考（未实现）

以下结构按同一口径初拟，用来检验坐标是否够用；接口一变，Q/κ 应跟着变。

| 结构 | Q | Γ | W | κ | E | 说明 |
| --- | --- | --- | --- | --- | --- | --- |
| 优先队列（ADT） | Extremal | — | — | — | — | 只固定选择语义，实现层未定 |
| B 树 | Key-eq | Total | Comparison | shape: height-bound, high-fanout；policy: split/merge | Paged | 公开范围/极值接口时 Q 升为 Order/Extremal |
| B+ 树 | Key-eq | Total | Comparison | shape: height-bound, high-fanout；policy: split/merge | Paged | 叶子链支持范围扫描时按接口调整 Q |
| Trie | Prefix | Prefix-partition | Prefix | shape: multiway | Linked(nodes) | 精确查找是前缀特例；若接口只有精确查找则 Q=Key-eq |
| Radix Tree | Prefix | Prefix-partition | Prefix | shape: compressed | Linked(nodes) | |
| kd-tree | Region | Spatial-partition | Region | policy: spatial split | Linked(nodes) | 最近邻等额外查询待扩展 Q |
| Quadtree | Region | Spatial-partition | Region | policy: spatial split | Linked(nodes) | |
| Treap | Key-eq | Total | Comparison | policy: randomized-priority | Linked(nodes) | 公开极值/顺序导航时加 Extremal/Order |

## 11. 开放问题

- 绝对最小性与完备性尚未证明：第 5 节只给出相对分离论证与构造性方法；要升级为定理，需先形式化结构宇宙、等价关系与“维度”的定义。`Q`、`Γ`、`W`、`κ` 的取值仍是开放词表，词表层面的完备性尚未证明，仍可能拆分或合并。
- Q、Γ、W 不是自由组合；例如 `Order` 通常要求 `Total-order`，合法组合还需要更明确的约束表。
- `I`（迭代器视图）目前只是注解，顺序、快照/实时、引用稳定性与失效规则尚未形式化进入坐标。
- ADT 层的 `O` 尚未形式化；Q 本身不唯一标识 ADT，表里靠接口名和主操作提供上下文。
- `aux` 目前是约定；辅助结构是否应进入 W/E/C 的正式分类，仍可讨论。
- 概率型结构（Bloom filter）、区间聚合（线段树/树状数组）、带辅助统计量的查询、最近邻查询等尚未稳定归位；判等语义、所有权、异常安全、确定性与随机化保证也还未建模。
