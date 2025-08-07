#pragma once

#include <iostream>


namespace mySTL{

enum class Color{ RED, BLACK };

template<typename Key, typename Value>
class rb_tree{
private:
    struct TreeNode{
        Key key;
        Value value;
        Color color;
        TreeNode* left;
        TreeNode* right;
        TreeNode* parent;

        TreeNode(const Key& key, const Value& value, Color color, TreeNode* parent = nullptr):
            key(key), value(value), color(color), left(nullptr), right(nullptr), parent(parent){}

        TreeNode():
            color(color), left(nullptr), right(nullptr), parent(parent){}
    };

private:
    TreeNode* root;
    TreeNode* Nil;
    size_t size;

    // 在红黑树中搜索某个键
    TreeNode* lookUp(Key key) const {
        TreeNode* curNode = root;
        while(curNode){
            if(curNode->key > key){
                curNode = curNode->left;
            }else if(curNode->key < key){
                curNode = curNode->right;
            }else{
                return curNode;
            }
        }
        // 没有搜索到，返回nullptr
        return nullptr;
    }

    // 获取某个节点的颜色
    Color getColor(const TreeNode* node) const {
        return node->color;
    }

    // 设置某个节点的颜色
    void setColor(TreeNode* node, Color color){
        node->color = color;
    }

    // 中序遍历，打印所有元素
    void inOrderTraversal(TreeNode* curNode) const {
        if(!curNode)
            return;
        inOrderTraversal(curNode->left);
        std::cout << curNode->key << ' ' << curNode->value << ' ';
        inOrderTraversal(curNode->right);
    }

    // 右旋节点
    void RotateRight(TreeNode* curNode){
        // 左节点替代原先的位置
        TreeNode* leftChild = curNode->left;
        if(curNode == root){
            root = leftChild;
        }else if(curNode == curNode->parent->left){
            curNode->parent->left = leftChild;
        }else{
            curNode->parent->right = leftChild;
        }
        leftChild->parent = curNode->parent;
        curNode->parent = leftChild;

        // 原节点的左节点变为leftChild的右节点，leftChild的右节点变为原节点
        curNode->left = leftChild->right;
        if(leftChild->right){
            // 如果leftChild的右节点非空，则更新其父节点指向
            leftChild->right->parent = curNode;
        }
        leftChild->right = curNode;
    }

    // 左旋节点
    void RotateLeft(TreeNode* curNode){
        // 右节点替代原先的位置
        TreeNode* rightChild = curNode->left;
        if(curNode == root){
            root = rightChild;
        }else if(curNode == curNode->parent->left){
            curNode->parent->left = rightChild;
        }else{
            curNode->parent->right = rightChild;
        }
        rightChild->parent = curNode->parent;
        curNode->parent = rightChild;

        // 原节点的右节点变为rightChild的左节点，rightChild的左节点变为原节点
        curNode->right = rightChild->left;
        if(rightChild->left){
            // 如果rightChild的右节点非空，则更新其父节点指向
            rightChild->left->parent = curNode;
        }
        rightChild->left = curNode;
    }

// 插入操作

    // 插入修复函数
    void insertFixup(TreeNode* target){
        // 只有父节点为红色节点时需要调整
        while(target->parent && target->parent->color == Color::RED){
            // 根据父节点是左节点还是右节点分情况讨论
            TreeNode* parent = target->parent;
            if(parent == parent->parent->left){
                // 父节点为左节点
                TreeNode* uncle = parent->parent->right;
                // 根据叔父节点的颜色分情况讨论
                if(uncle && (getColor(uncle) == Color::RED)){
                    // 叔父节点为红色时，不需要调整结构
                    // 1. 父节点与叔父节点染为黑色，祖父节点染为红色
                    setColor(parent, Color::BLACK);
                    setColor(uncle, Color::BLACK);
                    setColor(parent->parent, Color::RED);
                    // 2. 将祖父节点并入对应234树中的上一层，进行递归调整
                    target = parent->parent;
                }else{
                    // 不存在叔父节点或叔父节点为黑色时：
                    // 根据插入节点是左节点还是右节点分情况讨论
                    if(target == target->parent->right){
                        // LR情况：经旋转操作后变为LL情况
                        // target指向父节点
                        target = parent;                     
                        // LR情况下，父节点先左旋
                        RotateLeft(target);
                        parent = target->parent;
                    }
                    // LL情况：
                    // 修改颜色：父节点变为黑色，祖父节点变为红色
                    setColor(parent, Color::BLACK);
                    setColor(parent->parent, Color::RED);
                    // 祖父节点右旋
                    RotateRight(parent->parent);
                    // 不需要进行递归判断，调整完成
                    break;
                }
            }else{
                // 父节点为右节点，上述的对称情形
                TreeNode* uncle = parent->parent->left;
                if(uncle && (getColor(uncle) == Color::RED)){
                    setColor(parent, Color::BLACK);
                    setColor(uncle, Color::BLACK);
                    setColor(parent->parent, Color::RED);
                    target = parent->parent;
                }else{
                    if(target == target->parent->left){
                        target = parent;                     
                        RotateRight(target);
                        parent = target->parent;
                    }
                    setColor(parent, Color::BLACK);
                    setColor(parent->parent, Color::RED);
                    RotateLeft(parent->parent);
                    break;              
                }
            }
        }
        // 保证根节点颜色为黑色
        root->color = Color::BLACK;       
    }

    // 红黑树的插入过程与BST相同，但插入后需要调用insertFixup来修复红黑树
    void insertNode(const Key& key, const Value& value){
        // 新插入的节点都是红节点
        TreeNode* newNode = new TreeNode(key, value, Color::RED);
        TreeNode* parent = nullptr;       // 新插入节点的父节点

        // 从根节点开始搜索插入位置
        TreeNode* curNode = root;
        while(curNode){
            // 假设当前节点为待插入节点的父节点
            parent = curNode;
            if(curNode->key > key){
                curNode = curNode->left;
            }else if(curNode->key < key){
                curNode = curNode->right;
            }else{
                // 红黑树中已经有该键存在，插入失败
                delete newNode;
                return;
            }
        }

        // 找到了插入节点的父节点，判断插入在父节点的哪一侧
        if(!parent){
            // 树中原先没有节点，新节点成为根节点
            root = newNode;
        }else if(key < parent->key){
            parent->left = newNode;
        }else{
            parent->right = newNode;
        }

        // 调整红黑树
        insertFixup();
        ++size;
    }

// 几个删除函数的辅助函数

    // 用一个节点替换原节点（更新父节点指向）
    void replaceNode(TreeNode* targetNode, TreeNode* newNode){
        if(!targetNode->parent){
            // 目标节点没有父节点，说明它是根节点，所以替换节点成为根节点
            root = newNode;
        }
        if(targetNode = targetNode->parent->left){
            targetNode->parent->left = newNode;
        }else{
            targetNode->parent->right = newNode;
        }
        if(newNode){
            newNode->parent = targetNode->parent;
        }
    }

    // 搜索某个子树中的最小值
    TreeNode* findMinimumNode(TreeNode* node){
        TreeNode* ans = node;
        while(ans->left){
            ans = ans->left;
        }
        return ans;
    }

    // 断开节点与NIL节点的连接
    void dieConnectNil(){
        if(!Nil && !Nil->parent){
            return;
        }

        if(Nil == Nil->parent->left){
            Nil->parent->left = nullptr;
        }else{
            Nil->parent->right = nullptr;
        }
    }

// 删除操作

    // 删除修复
    void removeFixup(TreeNode* node){
        // 如果node是Nil节点且没有父节点，说明它是树中唯一一个节点，直接返回
        if(node == Nil && !node->parent){
            return;
        }

        // 递归调整到根
        while(node != root){
            // 如果节点是其父节点的左孩子
            if(node == node->parent->left){
                TreeNode* sibling = node->parent->right;

                // 情况1：节点的兄弟节点是红色的，需要通过旋转变为兄弟节点为黑色的情况处理
                if(getColor(sibling) == Color::RED){
                    setColor(sibling, Color::BLACK);
                    setColor(node->parent, Color::RED);
                    RotateLeft(node->parent);
                    // 更新兄弟节点
                    sibling = node->parent->right;
                }

                // 情况2：兄弟节点的两个子节点都是黑色的，父节点需要向下合并
                if(getColor(sibling->left) == Color::BLACK && getColor(sibling->right) == Color::BLACK){
                    // 兄弟节点染红
                    setColor(sibling, Color::RED);
                    // 如果父节点为红色，则只需要进行染色操作
                    if(getColor(node->parent) == Color::RED){
                        setColor(node->parent, Color::BLACK);
                        // 结束递归
                        node = root;
                        continue;
                    }
                    // 如果父节点是黑色，还需要递归调整父节点
                    else{
                        node = node->parent;
                    }
                }
                else{
                    // 情况3：兄弟节点的右孩子是黑色，左孩子是红色，旋转兄弟节点，变为兄弟节点的右孩子是红色的情况
                    if(getColor(sibling->left) == Color::RED){
                        // 兄弟节点的左孩子染黑，父节点染红
                        setColor(sibling->left, Color::BLACK);
                        setColor(node->parent, Color::RED);
                        // 右旋兄弟节点，兄弟节点成为新的父节点
                        RotateRight(sibling);
                        // 更新兄弟节点
                        sibling = node->parent->right;
                    }

                    // 情况4：兄弟节点的右孩子是红色的
                    // 兄弟节点（更新后的父节点）染为父节点的颜色
                    setColor(sibling, getColor(node->parent));
                    // 父节点与兄弟节点的右孩子（更新后的两个子节点）染为黑色
                    setColor(node->parent, Color::BLACK);
                    setColor(sibling->right, Color::BLACK);
                    // 左旋父节点
                    RotateLeft(node->parent);

                    // 结束递归
                    node->root;
                }
            }
            // 如果节点是其父节点的右孩子（上面的对称情况）
            else{
                TreeNode* sibling = node->parent->left;

                if(getColor(sibling) == Color::RED){
                    setColor(sibling, Color::BLACK);
                    setColor(node->parent, Color::RED);
                    RotateRight(node->parent);
                    // 更新兄弟节点
                    sibling = node->parent->left;
                }

                if(getColor(sibling->left) == Color::BLACK && getColor(sibling->right) == Color::BLACK){

                    setColor(sibling, Color::RED);
                    if(getColor(node->parent) == Color::RED){
                        setColor(node->parent, Color::BLACK);
                        node = root;
                        continue;
                    }else{
                        node = node->parent;
                    }
                }else{
                    if(getColor(sibling->right) == Color::RED){
                        setColor(sibling->right, Color::BLACK);
                        setColor(node->parent, Color::RED);
                        RotateLeft(sibling);
                        sibling = node->parent->left;
                    }

                    setColor(sibling, getColor(node->parent));
                    setColor(node->parent, Color::BLACK);
                    setColor(sibling->left, Color::BLACK);
                    RotateRight(node->parent);

                    node->root;
                }                
            }
        }
    }


    // 删除节点
    // 红黑树中删除节点可以转换为对其前驱/后驱节点的删除
    // 完成的任务：删除前后驱节点（并调整二叉树结构） + 在合适的位置调用删除修复函数removeFixup
    void deleteNode(TreeNode* del){
        TreeNode* rep = del;            // 替代节点

        TreeNode* parentRP;             // parentRP被用作替代节点相关父节点修复的“参考节点”
                                        // 主要用于下面情况1、2中确定Nil节点的挂接位置，修复从Nil节点开始

        TreeNode* childRP = nullptr;    // 替代节点的子节点
                                        // 主要用于下面情况3中确定修复的开始位置，修复从childRP开始

        Color origCol = getColor(del);  // origCol记录了被删除节点前驱/后驱节点的颜色，如果其颜色为黑色则需要进行红黑树修复
                                        // 当被删除节点为叶子节点（没有前驱/后驱节点）时，记录被删除节点颜色

        // 情况1：如果被删除节点没有左节点（包含了左右节点都没有的情况）
        if(!del->left){
            // 被删除节点的右节点成为替代节点
            rep = del->right;
            parentRP = del->parent;     // 需要记录删除节点的父节点信息，便于后续修复中正确处理Nil节点的挂接和修复
            origCol = getColor(rep);
            replaceNode(del, rep);
        }
        // 情况2：如果被删除节点没有右节点（上面的对称情形）
        else if(!del->right){
            rep = del->left;
            parentRP = del->parent;
            origCol = getColor(rep);
            replaceNode(del, rep);           
        }
        // 情况3：如果被删除节点左右节点都有
        else{
            // 寻找被删除节点的后驱节点（右子树中最小的节点）作为替代节点
            rep = findMinimumNode(del->right);
            origCol = getColor(rep);

            // 如果替代节点不是被删除节点的直接孩子
            if(rep != del->right){
                // 替代节点的右孩子需要维护（替代节点已经是最小了，不可能还有左节点）
                childRP = rep->right;
                // 更新右孩子的父节点
                parentRP = rep->parent;
                parentRP->left = childRP;
                if(childRP){
                    childRP->parent = parentRP;
                }

                // 将替代节点移到删除节点位置
                // 更新孩子节点
                del->left->parent = rep;
                del->right->parent = rep;
                rep->left = del->left;
                rep->right = del->right;
                // 更新父节点
                replaceNode(del, rep);
            }
            // 如果替代节点是被删除节点的直接右孩子
            else{
                // 记录替代节点的右孩子（无须更新该右孩子的父节点）
                childRP = rep->right;
                // 将替代节点移到删除节点位置
                // 更新孩子节点
                rep->left = del->left;
                // 更新父节点
                replaceNode(del, rep);

                // 更新parentRP为rep
                // 替代节点继承了删除节点的位置，无需挂接额外的Nil节点，修复从替代节点的位置直接进行即可
                parentRP = rep;
            }
        }

        // 如果替代节点存在（被删除节点不是叶子节点），置替代节点的颜色为被删除节点的颜色
        // 到这步为止完成了所有的交换操作
        if(rep){
            setColor(rep, del->color);
        }

        // 如果被删除节点是黑色叶子节点，或替代节点为黑色，则需要进行红黑树的修复操作
        if(origCol == Color::BLACK){
            // 如果是情况3，则从记录的孩子节点开始修复红黑树（child接管了替代节点原先的位置）
            if(childRP){
                removeFixup(childRP);
            }
            // 如果是情况1或2（被删除节点至少缺少一个孩子）
            // 为了保持红黑树结构的完整性，需要将Nil与树进行挂接，并从Nil开始调整
            else{
                // 将Nil与树进行挂接
                Nil->parent = parentRP;
                if(parentRP){
                    if(!parentRP->left){
                        parentRP->left = Nil;
                    }else{
                        parentRP->right = Nil;
                    }
                }
                // 从Nil开始修复
                removeFixup(Nil);
                // 断开Nil与树的连接
                dieConnectNil();
            }
        }
    }

public:
    // 构造函数
    rb_tree(): root(nullptr), size(0), Nil(new TreeNode()){
        Nil->color = Color::BLACK;
    }

    // 插入
    void insert(const Key& key, const Value& value){
        insertNode(key, value);
    }

    // 删除
    void remove(const Key& key){
        TreeNode* del = lookUp(key);
        if(del){
            deleteNode(del);
            --size;
        }
    }

    // 返回一个键对应的值
    Value* at(const Key& key){
        TreeNode* node = lookUp(key);
        if(node){
            return &node->value;
        }else{
            return nullptr;
        }
    }

    size_t getSize(){
        return size;
    }

    bool empty(){
        return size == 0;
    }

    void print(){
        inOrderTraversal(root);
        std::cout << std::endl;
    }

    void clear(){
        deleteTree(root);
        size = 0;
    }

    ~rb_tree(){
        deleteTree(root);
    }

private:
    void deleteTree(TreeNode* curNode){
        if(!curNode){
            return;
        }
        deleteTree(curNode->left);
        deleteTree(curNode->right);
        delete curNode;
    }
};


}