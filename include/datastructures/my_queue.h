#ifndef MY_QUEUE_HPP
#define MY_QUEUE_HPP

#include <cstddef>
#include <stdexcept>
#include <utility>

namespace datastructures {

/**
 * - Hoàn toàn độc lập, không dùng thư viện ngoài.
 * - Hỗ trợ Move Semantics hoàn hảo cho std::unique_ptr (push(T&&)).
 * - Thao tác push (tail), pop (head), front (head) đều đạt độ phức tạp O(1).
 * - Giải phóng bộ nhớ sạch sẽ, RAII an toàn (Zero Memory Leak).
 */
template <typename T>
class my_queue {
private:
    struct Node {
        T data;
        Node* next{nullptr};
        explicit Node(T&& val) : data(std::move(val)), next(nullptr) {}
        explicit Node(const T& val) : data(val), next(nullptr) {}
    };

    Node* m_head{nullptr};
    Node* m_tail{nullptr};
    std::size_t m_size{0};

public:
    my_queue() = default;

    ~my_queue() {
        clear();
    }

    // Không cho phép Copy vì T có thể là std::unique_ptr
    my_queue(const my_queue&) = delete;
    my_queue& operator=(const my_queue&) = delete;

    // Hỗ trợ Move Semantics
    my_queue(my_queue&& other) noexcept
        : m_head(other.m_head), m_tail(other.m_tail), m_size(other.m_size) {
        other.m_head = nullptr;
        other.m_tail = nullptr;
        other.m_size = 0;
    }

    my_queue& operator=(my_queue&& other) noexcept {
        if (this != &other) {
            clear();
            m_head = other.m_head;
            m_tail = other.m_tail;
            m_size = other.m_size;
            other.m_head = nullptr;
            other.m_tail = nullptr;
            other.m_size = 0;
        }
        return *this;
    }

    // thêm phần tử vào cuối hàng đợi bằng cách di chuyển quyền sở hữu
    void push(T&& value) {
        Node* newNode = new Node(std::move(value));
        if (empty()) {
            m_head = m_tail = newNode;
        } else {
            m_tail->next = newNode;
            m_tail = newNode;
        }
        ++m_size;
    }

    // thêm bản sao phần tử vào cuối hàng đợi
    void push(const T& value) {
        Node* newNode = new Node(value);
        if (empty()) {
            m_head = m_tail = newNode;
        } else {
            m_tail->next = newNode;
            m_tail = newNode;
        }
        ++m_size;
    }

    // xóa phần tử ở đầu hàng đợi
    void pop() {
        if (empty()) {
            return;
        }
        Node* temp = m_head;
        m_head = m_head->next;
        if (m_head == nullptr) {
            m_tail = nullptr;
        }
        delete temp; // Destructor của T tự động được gọi
        --m_size;
    }

    // lấy phần tử ở đầu hàng đợi
    T& front() {
        if (empty()) {
            throw std::out_of_range("my_queue::front called on an empty queue");
        }
        return m_head->data;
    }

    // lấy phần tử ở đầu hàng đợi ở chế độ chỉ đọc
    const T& front() const {
        if (empty()) {
            throw std::out_of_range("my_queue::front called on an empty queue");
        }
        return m_head->data;
    }

    // kiểm tra hàng đợi có đang rỗng hay không
    bool empty() const noexcept {
        return m_size == 0;
    }

    // trả về số lượng phần tử hiện có trong hàng đợi
    std::size_t size() const noexcept {
        return m_size;
    }

    // xóa toàn bộ các phần tử trong hàng đợi
    void clear() noexcept {
        while (!empty()) {
            pop();
        }
    }

    // duyệt qua từng phần tử từ đầu đến cuối hàng đợi
    template <typename Func>
    void forEach(Func&& func) {
        Node* curr = m_head;
        while (curr != nullptr) {
            func(curr->data);
            curr = curr->next;
        }
    }

    // duyệt qua từng phần tử ở chế độ chỉ đọc
    template <typename Func>
    void forEach(Func&& func) const {
        const Node* curr = m_head;
        while (curr != nullptr) {
            func(curr->data);
            curr = curr->next;
        }
    }
};

}

#endif
