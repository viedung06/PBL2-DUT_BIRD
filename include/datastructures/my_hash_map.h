#ifndef MY_HASH_MAP_HPP
#define MY_HASH_MAP_HPP

#include <cstddef>
#include <functional>
#include <utility>
#include <vector>

namespace datastructures {

template <typename Key, typename Value, typename Hash = std::hash<Key>>
class my_hash_map {
private:
    struct Node {
        std::pair<const Key, Value> entry;
        Node* next{nullptr};

        template <typename K, typename V>
        Node(K&& key, V&& value)
            : entry(std::forward<K>(key), std::forward<V>(value)) {}
    };

public:
    class iterator {
        friend class my_hash_map;

    public:
        std::pair<const Key, Value>& operator*() const { return m_node->entry; }
        std::pair<const Key, Value>* operator->() const { return &m_node->entry; }

        iterator& operator++() {
            if (m_node != nullptr) {
                m_node = m_owner->nextNode(m_node);
            }
            return *this;
        }

        iterator operator++(int) {
            iterator previous = *this;
            ++(*this);
            return previous;
        }

        bool operator==(const iterator& other) const {
            return m_owner == other.m_owner && m_node == other.m_node;
        }
        bool operator!=(const iterator& other) const { return !(*this == other); }

    private:
        iterator(my_hash_map* owner, Node* node) : m_owner(owner), m_node(node) {}
        my_hash_map* m_owner;
        Node* m_node;
    };

    class const_iterator {
        friend class my_hash_map;

    public:
        const std::pair<const Key, Value>& operator*() const { return m_node->entry; }
        const std::pair<const Key, Value>* operator->() const { return &m_node->entry; }

        const_iterator& operator++() {
            if (m_node != nullptr) {
                m_node = m_owner->nextNode(m_node);
            }
            return *this;
        }

        const_iterator operator++(int) {
            const_iterator previous = *this;
            ++(*this);
            return previous;
        }

        bool operator==(const const_iterator& other) const {
            return m_owner == other.m_owner && m_node == other.m_node;
        }
        bool operator!=(const const_iterator& other) const { return !(*this == other); }

    private:
        const_iterator(const my_hash_map* owner, const Node* node) : m_owner(owner), m_node(node) {}
        const my_hash_map* m_owner;
        const Node* m_node;
    };

    my_hash_map() : m_buckets(8, nullptr) {}

    ~my_hash_map() { clear(); }

    my_hash_map(const my_hash_map&) = delete;
    my_hash_map& operator=(const my_hash_map&) = delete;

    // trả về bộ lặp trỏ tới phần tử đầu tiên trong bảng băm
    iterator begin() { return iterator(this, firstNode()); }
    // trả về bộ lặp hằng trỏ tới phần tử đầu tiên
    const_iterator begin() const { return const_iterator(this, firstNode()); }
    // trả về bộ lặp hằng trỏ tới phần tử đầu tiên
    const_iterator cbegin() const { return begin(); }

    // trả về bộ lặp kết thúc bảng băm
    iterator end() { return iterator(this, nullptr); }
    // trả về bộ lặp hằng kết thúc bảng băm
    const_iterator end() const { return const_iterator(this, nullptr); }
    // trả về bộ lặp hằng kết thúc bảng băm
    const_iterator cend() const { return end(); }

    // tìm phần tử theo khóa và trả về bộ lặp tương ứng
    iterator find(const Key& key) {
        Node* node = findNode(key);
        return iterator(this, node);
    }

    // tìm phần tử theo khóa ở chế độ chỉ đọc
    const_iterator find(const Key& key) const {
        const Node* node = findNode(key);
        return const_iterator(this, node);
    }

    // chèn cặp khóa và giá trị mới nếu khóa chưa tồn tại
    template <typename K, typename V>
    std::pair<iterator, bool> emplace(K&& key, V&& value) {
        auto existing = find(key);
        if (existing != end()) {
            return {existing, false};
        }

        if ((m_size + 1) * 4 > m_buckets.size() * 3) {
            rehash(m_buckets.size() * 2);
        }

        const std::size_t index = bucketIndex(key);
        Node* node = new Node(std::forward<K>(key), std::forward<V>(value));
        node->next = m_buckets[index];
        m_buckets[index] = node;
        ++m_size;
        return {iterator(this, node), true};
    }

    // truy cập giá trị theo khóa hoặc tạo mới nếu chưa có
    Value& operator[](const Key& key) {
        auto existing = find(key);
        if (existing != end()) {
            return existing->second;
        }
        return emplace(key, Value{}).first->second;
    }

    // xóa toàn bộ các nút và giải phóng bộ nhớ
    void clear() noexcept {
        for (Node*& head : m_buckets) {
            while (head != nullptr) {
                Node* next = head->next;
                delete head;
                head = next;
            }
        }
        m_size = 0;
    }

    // trả về số lượng phần tử hiện có trong bảng băm
    std::size_t size() const noexcept { return m_size; }
    // kiểm tra bảng băm có đang rỗng hay không
    bool empty() const noexcept { return m_size == 0; }

private:
    // tìm nút đầu tiên khác rỗng trong các ngăn chứa
    Node* firstNode() {
        for (Node* head : m_buckets) {
            if (head != nullptr) {
                return head;
            }
        }
        return nullptr;
    }

    const Node* firstNode() const {
        for (const Node* head : m_buckets) {
            if (head != nullptr) {
                return head;
            }
        }
        return nullptr;
    }

    Node* nextNode(Node* node) {
        if (node->next != nullptr) {
            return node->next;
        }

        for (std::size_t index = bucketIndex(node->entry.first) + 1; index < m_buckets.size(); ++index) {
            if (m_buckets[index] != nullptr) {
                return m_buckets[index];
            }
        }
        return nullptr;
    }

    const Node* nextNode(const Node* node) const {
        if (node->next != nullptr) {
            return node->next;
        }

        for (std::size_t index = bucketIndex(node->entry.first) + 1; index < m_buckets.size(); ++index) {
            if (m_buckets[index] != nullptr) {
                return m_buckets[index];
            }
        }
        return nullptr;
    }

    // tính chỉ số ngăn chứa từ giá trị băm của khóa
    std::size_t bucketIndex(const Key& key) const {
        return m_hash(key) % m_buckets.size();
    }

    // tìm nút chứa khóa cần tra cứu
    Node* findNode(const Key& key) {
        for (Node* node = m_buckets[bucketIndex(key)]; node != nullptr; node = node->next) {
            if (node->entry.first == key) {
                return node;
            }
        }
        return nullptr;
    }

    const Node* findNode(const Key& key) const {
        for (const Node* node = m_buckets[bucketIndex(key)]; node != nullptr; node = node->next) {
            if (node->entry.first == key) {
                return node;
            }
        }
        return nullptr;
    }

    // mở rộng số ngăn chứa và phân bổ lại toàn bộ phần tử
    void rehash(std::size_t bucketCount) {
        std::vector<Node*> newBuckets(bucketCount, nullptr);
        std::vector<std::pair<Node*, std::size_t>> placements;
        placements.reserve(m_size);

        for (Node* head : m_buckets) {
            while (head != nullptr) {
                placements.emplace_back(head, m_hash(head->entry.first) % bucketCount);
                head = head->next;
            }
        }

        for (const auto& placement : placements) {
            Node* node = placement.first;
            node->next = newBuckets[placement.second];
            newBuckets[placement.second] = node;
        }
        m_buckets.swap(newBuckets);
    }

    std::vector<Node*> m_buckets;
    std::size_t m_size{0};
    Hash m_hash{};
};

} // namespace datastructures

#endif
