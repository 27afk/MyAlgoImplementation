// Online C++ compiler to run C++ program online
#include <iostream>
#include <vector>
#include <cstdint>
#include <algorithm>

uint64_t Compress(uint64_t x, uint64_t mask) {
    uint64_t sketch = 0;
    int sketch_bit = 0;
    
    for (int i = 0; i < 64; i++) {
        if ((mask >> i) & 1) {
            if ((x >> i) & 1) {
                sketch |= (1ULL << sketch_bit);
            }
            sketch_bit++;
        }
    }
    return sketch;
}

uint64_t store(std::vector <uint64_t> x){
    
    std::vector <uint64_t> out_vec = x;
    uint64_t master_mask = 0;
    uint64_t out = 0;
    std::sort(out_vec.begin(), out_vec.end());
    
    // get all the differences
    for(int i = 0; i < x.size()-1; i++){
        master_mask |= out_vec[i] ^ out_vec[i+1];
    }
    
    for(int i = 0; i < out_vec.size(); i++){
        uint64_t sketch = Compress(out_vec[i], master_mask);
        // basically means it puts the compressed 8 bits into the 64 bit out variable and then also adds an extra 1 as a buffer for next one
        out |= ((1ULL << 8 | sketch )<<(i*9));
    }
    return out;
}

void rip_off_fusion_tree(uint64_t fused_keys, int num_elements) {
    for (int i = 0; i < num_elements; i++) {

        uint64_t slot = (fused_keys >> (i * 9));
        
        uint64_t sketch = slot & 0xFF;
        
        uint64_t buffer = (slot >> 8) & 1;
        
        std::cout << "Slot " << i << ": [Buffer: " << buffer 
                  << "] [Sketch: " << sketch << "]" << std::endl;
    }
}

int main() {
    std::vector<uint64_t> a;
    for(int i = 0; i < 7; i++) {
        uint64_t b;
        std::cin >> b;
        a.push_back(b);
    }

    uint64_t fused_keys = store(a);
    
    std::sort(a.begin(), a.end());

    std::cout << "find a number:" << std::endl;
    uint64_t c;
    std::cin >> c;

    uint64_t search_mask = 0;
    for(int i = 0; i < (int)a.size()-1; i++) {
        search_mask |= a[i] ^ a[i+1];
    }
    
    uint64_t q_sketch = Compress(c, search_mask);

    uint64_t broadcast = q_sketch * 0x0040201008040201;

    uint64_t result = fused_keys - broadcast;

    uint64_t buffer_mask = 0x4020100804020100;
    int approx_idx = __builtin_popcountll(result & buffer_mask);

    int final_idx = 7 - approx_idx; 
    if (final_idx < 0) final_idx = 0;
    if (final_idx > 6) final_idx = 6;

    while (final_idx + 1 < 7 && a[final_idx + 1] <= c) final_idx++;
    while (final_idx >= 0 && a[final_idx] > c) final_idx--;

    if (final_idx >= 0) {
        std::cout << "Predecessor: " << a[final_idx] << std::endl;
    } else {
        std::cout << "Smaller than all keys." << std::endl;
    }

    return 0;
}
