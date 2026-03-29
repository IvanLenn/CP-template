struct tree {
    tree *l, *r;
    int key, val, height, aug;
    tree() : l(nullptr), r(nullptr), key(-1), val(0), height(0), aug(0) {}
};

struct AVL {
    tree *root;
    AVL() : root(nullptr) {}
    int height(tree* t) {
        if (t == NULL) return 0;
        return t->height;
    }
    tree* leaf(int k, int v) {
        tree* t = new(tree);
        t->key = k;
        t->val = v;
        t->height = 1;
        t->aug = v;
        return t;
    }
    tree* lookup(tree* t, int k) {
        if (t == nullptr) return t;
        if (t->key == k) return t;
        if (t->key < k) return lookup(t->r, k);
        if (t->key > k) return lookup(t->l, k);
    }
    tree* sample(tree* t, int w) {
        assert(t != nullptr);
        int laug = aug(t->l);
        if (w <= laug) return sample(t->l, w);
        if (w > laug && w <= laug + t->val) return t;
        return sample(t->r, w - laug - t->val);
    }
    int count_less(tree* t, int k) {
        if (t == nullptr) return 0;
        if (t->key >= k) return count_less(t->l, k);
        return count_less(t->r, k) + t->val + aug(t->l);
    }

    int aug(tree* t) {
        if (t == nullptr) return 0;
        return t->aug;
    }
    void fix_aug(tree* t) {
        if (t != nullptr) {
            t->aug = aug(t->l) + aug(t->r) + t->val;
        }
    }

    tree* find_min(tree* t) {
        if (t == nullptr) return nullptr;
        while (t->l) t = t->l;
        return t;
    }

    tree* remove(tree* t, int k) {
        if (t == nullptr) return nullptr;
        if (t->key > k) {
            t->l = remove(t->l, k);
            t = rebalance_right(t);
        }
        else if (t->key < k) {
            t->r = remove(t->r, k);
            t = rebalance_left(t);
        }
        else {
            if (t->l == nullptr || t->r == nullptr) {
                tree* tmp = t->l;
                if (tmp == nullptr) tmp = t->r;
                delete t;
                return tmp;
            }
            tree* r_min = find_min(t->r);
            t->key = r_min->key;
            t->val = r_min->val;
            t->r = remove(t->r, r_min->key);
            t = rebalance_left(t);
        }
        return t;
    }

    tree* insert(tree* t, int k, int v) {
        if (t == nullptr) return leaf(k, v);
        if (t->key == k) {
            t->val = v;
            fix_aug(t);
        }
        else if (t->key > k) {
            t->l = insert(t->l, k, v);
            t = rebalance_left(t);
        }
        else {
            t->r = insert(t->r, k, v);
            t = rebalance_right(t);
        }
        return t;
    }
    void fix_height(tree* t) {
        t->height = 1 + max(height(t->l), height(t->r));
    }
    tree* rebalance_right(tree* t) {
        if (height(t->r) - height(t->l) == 2) {
            if (height(t->r->r) >= height(t->r->l)) t = rotate_left(t);
            else {
                t->r = rotate_right(t->r);
                t = rotate_left(t);
            }
        }
        else fix_height(t);
        fix_aug(t);
        return t;
    }
    tree* rebalance_left(tree* t) {
        if (height(t->l) - height(t->r) == 2) {
            if (height(t->l->l) >= height(t->l->r)) t = rotate_right(t);
            else {
                t->l = rotate_left(t->l);
                t = rotate_right(t);
            }
        }
        else fix_height(t);
        fix_aug(t);
        return t;
    }
    tree* rotate_left(tree* t) {
        tree* right = t->r;
        t->r = right->l;
        right->l = t;
        fix_height(t);
        fix_height(right);
        fix_aug(t);
        fix_aug(right);
        return right;
    }
    tree* rotate_right(tree* t) {
        tree* left = t->l;
        t->l = left->r;
        left->r = t;
        fix_height(t);
        fix_height(left);
        fix_aug(t);
        fix_aug(left);
        return left;
    }
};
