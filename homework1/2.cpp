#include <iostream>
#include <stdexcept>

class smart_array {
private:
    int* data;
    size_t size;
    size_t capacity;

public:
    smart_array(size_t initial_capacity)
        : data(nullptr), size(0), capacity(initial_capacity) {
        if (capacity == 0) {
            throw std::invalid_argument("Capacity must be greater than 0");
        }
        data = new int[capacity];
    }

    ~smart_array() {
        delete[] data;
    }

    smart_array(const smart_array& other)
        : data(nullptr), size(other.size), capacity(other.capacity) {
        data = new int[capacity];
        for (size_t i = 0; i < size; ++i) {
            data[i] = other.data[i];
        }
    }

    smart_array& operator=(const smart_array& other) {
        if (this != &other) {
            smart_array temp(other);

            std::swap(data, temp.data);
            std::swap(size, temp.size);
            std::swap(capacity, temp.capacity);
        }
        return *this;
    }

    void add_element(int value) {
        if (size >= capacity) {
            size_t new_capacity = capacity * 2;
            int* new_data = new int[new_capacity];

            for (size_t i = 0; i < size; ++i) {
                new_data[i] = data[i];
            }

            delete[] data;
            data = new_data;
            capacity = new_capacity;
        }

        data[size] = value;
        ++size;
    }

    int get_element(size_t index) const {
        if (index >= size) {
            throw std::out_of_range("Index out of range");
        }
        return data[index];
    }

    size_t get_size() const {
        return size;
    }

    size_t get_capacity() const {
        return capacity;
    }

    void print() const {
        std::cout << "Array (size = " << size << ", capacity = " << capacity << "): ";
        for (size_t i = 0; i < size; ++i) {
            std::cout << data[i] << " ";
        }
        std::cout << std::endl;
    }
};

int main() {
    try {
        smart_array arr(5);
        arr.add_element(1);
        arr.add_element(4);
        arr.add_element(155);
        arr.add_element(14);
        arr.add_element(15);

        std::cout << "arr: ";
        arr.print();

        smart_array new_array(2);
        new_array.add_element(44);
        new_array.add_element(34);

        std::cout << "new_array: ";
        new_array.print();

        arr = new_array;

        std::cout << "\nПосле присваивания arr = new_array:\n";
        std::cout << "arr: ";
        arr.print();
        std::cout << "new_array: ";
        new_array.print();

        new_array.add_element(99);

        std::cout << "\nПосле добавления 99 в new_array:\n";
        std::cout << "arr: ";
        arr.print();
        std::cout << "new_array: ";
        new_array.print();

        smart_array copied_arr = arr;
        std::cout << "\ncopied_arr: ";
        copied_arr.print();

    }
    catch (const std::exception& ex) {
        std::cout << "Ошибка: " << ex.what() << std::endl;
    }

    return 0;
}