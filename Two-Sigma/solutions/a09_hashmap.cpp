// Reference solution for A09. Spoilers.
//
// Key ideas:
//   1. Storage = vector of buckets; each bucket is a singly linked list of
//      (key, value) nodes. bucket index = hash(key) % number of buckets.
//   2. put: walk the key's bucket. Found -> overwrite the value (no resize).
//      Not found -> add a node at the head of the list, size++, then check the load.
//   3. Resize when size > 0.75 * buckets (written as size * 4 > buckets * 3 to stay
//      in integers): double the bucket count and REHASH every node with the new
//      modulus. Copying bucket i to new bucket i is the classic bug: a key's bucket
//      depends on the bucket count.
//   4. remove: walk with a pointer to the link (Node**), so removing the head,
//      the middle or the tail of a chain is the same code.
//   5. badHash mode sends every key to bucket 0, so all keys collide in one chain;
//      the code above still works, just in O(n) per operation.
//
// Cost: O(1) average per operation, O(n) worst case (everything in one chain);
//       resizing is O(n) but happens rarely, so it is O(1) amortized.
#include <bits/stdc++.h>
using namespace std;

class HashMap {
public:
    explicit HashMap(bool badHash = false) : buckets(16, nullptr), badHash(badHash) {}

    ~HashMap() {
        for (Node* head : buckets) {
            freeChain(head);
        }
    }

    // owns raw pointers: forbid copies so a node is never freed twice
    HashMap(const HashMap&) = delete;
    HashMap& operator=(const HashMap&) = delete;

    void put(long long key, long long value) {
        size_t b = bucketOf(key, buckets.size());
        for (Node* node = buckets[b]; node != nullptr; node = node->next) {
            if (node->key == key) {
                node->value = value;  // update: size unchanged, no resize
                return;
            }
        }
        buckets[b] = new Node{key, value, buckets[b]};  // insert at the head
        count++;
        if (count * 4 > buckets.size() * 3) {  // idea 3: load factor > 0.75
            rehash(buckets.size() * 2);
        }
    }

    optional<long long> get(long long key) const {
        size_t b = bucketOf(key, buckets.size());
        for (Node* node = buckets[b]; node != nullptr; node = node->next) {
            if (node->key == key) {
                return node->value;
            }
        }
        return nullopt;
    }

    bool remove(long long key) {
        // idea 4: `link` points at the pointer that points at the current node
        Node** link = &buckets[bucketOf(key, buckets.size())];
        while (*link != nullptr) {
            Node* node = *link;
            if (node->key == key) {
                *link = node->next;  // unlink
                delete node;
                count--;
                return true;
            }
            link = &node->next;
        }
        return false;
    }

    size_t size() const { return count; }

    size_t bucketCount() const { return buckets.size(); }

private:
    struct Node {
        long long key;
        long long value;
        Node* next;
    };

    vector<Node*> buckets;  // buckets[i] = head of chain i (nullptr if empty)
    size_t count = 0;
    bool badHash;

    size_t bucketOf(long long key, size_t numBuckets) const {
        if (badHash) {
            return 0;  // idea 5
        }
        // splitmix64 mixing: spreads nearby or patterned keys (e.g. multiples of 2^20)
        // over all buckets instead of piling them into a few
        uint64_t x = (uint64_t)key + 0x9e3779b97f4a7c15ULL;
        x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
        x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
        x ^= x >> 31;
        return x % numBuckets;
    }

    void rehash(size_t newCount) {
        vector<Node*> newBuckets(newCount, nullptr);
        for (Node* node : buckets) {
            while (node != nullptr) {
                Node* next = node->next;
                size_t b = bucketOf(node->key, newCount);  // recompute with the NEW size
                node->next = newBuckets[b];                // move the node, no copy
                newBuckets[b] = node;
                node = next;
            }
        }
        buckets.swap(newBuckets);
    }

    static void freeChain(Node* node) {
        while (node != nullptr) {
            Node* next = node->next;
            delete node;
            node = next;
        }
    }
};
