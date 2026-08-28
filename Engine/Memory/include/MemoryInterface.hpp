#include "LoggingSystem.hpp"
#include "MemoryPool.hpp"
#include <iostream>

#include <utility> // required for std::forward
#include <new> // required for placement new

class MemoryInterface 
{
    private: 
    static inline BUMP_ALLOCATOR* m_bump_allocator = nullptr;
    static inline FREE_LIST_ALLOCATOR* m_free_list_allocator = nullptr;
    
    public: 
    MemoryInterface(){}; 
    ~MemoryInterface()=default; 
    
    static void shutdown()
    {
        if (m_bump_allocator != nullptr) {
            delete m_bump_allocator;
            m_bump_allocator = nullptr;
        }
        if (m_free_list_allocator != nullptr) {
            delete m_free_list_allocator;
            m_free_list_allocator = nullptr;
        }
    }
    static void initalise(size_t num_nodes, size_t node_size, AllocatorType allocator_type){
        
        //if FREELIST allocated already - exit 
        if (allocator_type == AllocatorType::FREE_LIST_ALLOCATOR && m_free_list_allocator != nullptr) {
            std::cout << "Free List Allocator already initialized" << std::endl;
            return;
        }
        if (allocator_type == AllocatorType::BUMP_ALLOCATOR && m_bump_allocator != nullptr) {
            std::cout << "Bump Allocator already initialized" << std::endl;
            return;
        }

        // Initialize the appropriate allocator based on the allocator_type
        switch (allocator_type) {
            case AllocatorType::BUMP_ALLOCATOR:
                m_bump_allocator = BUMP_ALLOCATOR::Get_Instance(num_nodes, node_size);
                break;
            case AllocatorType::FREE_LIST_ALLOCATOR:
                m_free_list_allocator = FREE_LIST_ALLOCATOR::Get_Instance(node_size, num_nodes);
                break;
            default:
                std::cout << "Invalid allocator type" << std::endl;
                break;
        }    
    }
    
    BUMP_ALLOCATOR* getBumpAllocator() { return m_bump_allocator; }
    FREE_LIST_ALLOCATOR* getFreeListAllocator() { return m_free_list_allocator; }
    
    template <typename T,  AllocatorType Alloctype, typename... Args> 
    T* requestMemory(Args&&... args);
    template <typename T,  AllocatorType Alloctype>
    void releaseMemory(T* ptr);
};

/// @brief Requests memory from the specified allocator
/// @tparam T 
/// @tparam Alloctype 
/// @return sizeof(T) bytes of memory from initalised interface allocator, Defined on initialise() function call.
template <typename T, AllocatorType Alloctype, typename... Args>
T* MemoryInterface::requestMemory(Args&&... args) {
    void* memory = nullptr;
    if (m_bump_allocator == nullptr && Alloctype == AllocatorType::BUMP_ALLOCATOR) {
        std::cerr << "Bump Allocator is not initialized" << std::endl;
        return nullptr;
    }
    if (m_free_list_allocator == nullptr && Alloctype == AllocatorType::FREE_LIST_ALLOCATOR) {
        std::cerr << "Free List Allocator is not initialized" << std::endl;
        return nullptr;
    }
    // check if requested T class is valid size 
    if(sizeof(T) > (Alloctype == AllocatorType::BUMP_ALLOCATOR ? m_bump_allocator->getNodeSize() : m_free_list_allocator->getBlockSize())) {
        std::cerr << "Requested type size exceeds allocator block size" << std::endl;
        return nullptr;
    }

    if constexpr(Alloctype == AllocatorType::BUMP_ALLOCATOR) {
        if (m_bump_allocator == nullptr) {
            std::cerr << "Bump Allocator is not initialized" << std::endl;
            return nullptr;
        }
        // return static_cast<T*>(m_bump_allocator->allocate());
        memory = m_bump_allocator->allocate();
        // Placement new to construct the object in the allocated memory
    } else if constexpr(Alloctype == AllocatorType::FREE_LIST_ALLOCATOR) {
        if (m_free_list_allocator == nullptr) {
            std::cerr << "Free List Allocator is not initialized" << std::endl;
            return nullptr;
        }
        // return static_cast<T*>(m_free_list_allocator->allocate());
        memory = m_free_list_allocator->allocate();
         // Placement new to construct the object in the allocated memory
    } else {
        static_assert(Alloctype == AllocatorType::BUMP_ALLOCATOR || Alloctype == AllocatorType::FREE_LIST_ALLOCATOR, "Invalid allocator type");
    }
    if (memory == nullptr) {
        std::cerr << "Memory allocation failed" << std::endl;
        return nullptr;
    }
    return ::new(memory) T(std::forward<Args>(args)...); // Placement new to construct the object in the allocated memory 
}

/// @brief Releases memory back to the specified allocator
/// @tparam T 
/// @tparam Alloctype 
/// @param ptr 
template <typename T, AllocatorType Alloctype> 
void MemoryInterface::releaseMemory(T* ptr) {
    //needs to check if Allocator is a valid allocator 

    if (ptr == nullptr) {
        std::cerr << "Cannot release a null pointer" << std::endl;
        return;
    }
    ptr->~T(); // Call the destructor of T
    if constexpr(Alloctype == AllocatorType::BUMP_ALLOCATOR) {
        if (m_bump_allocator == nullptr) {
            std::cerr << "Bump Allocator is not initialized" << std::endl;
            return;
        }
        m_bump_allocator->deallocate(ptr);
    } else if constexpr(Alloctype == AllocatorType::FREE_LIST_ALLOCATOR) {
        if (m_free_list_allocator == nullptr) {
            std::cerr << "Free List Allocator is not initialized" << std::endl;
            return;
        }
        m_free_list_allocator->deallocate(ptr);
    } else {
        static_assert(Alloctype == AllocatorType::BUMP_ALLOCATOR || Alloctype == AllocatorType::FREE_LIST_ALLOCATOR, "Invalid allocator type");
    }
}