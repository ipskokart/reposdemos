#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include <stdio.h>
#include "pseudolr.h"
#include <unordered_map>
#include <list>



template <typename Key, typename Value>
class lru_cache {

public:

    explicit lru_cache(size_t capacity) : capacity_(capacity) {}

    bool try_get(const Key& key, Value* out) {
        auto it = map_.find(key);
        if (it == map_.end()) return false;

        items_.splice(items_.begin(), items_, it->second);
        *out = it->second->second;
        return true;
    }

    void put (const Key& key, const Value& value) {
        auto it = map_.find(key);
        if (it != map_.end()) {
            it->second->second = value;
            items_.splice(items_.begin(), items_, it->second);
            return;
        }


ы
        if (items_.size() == capacity_) {
            auto last = std::prev(items_.end());
            map_.erase(last->first);
            items_.pop_back();
        }

        items_.emplace_front(key, value);
        map_[key] = items_.begin();
    }

private:

    size_t capacity_;
    std::list<std::pair<Key, Value>> items_;
    std::unordered_map<Key, typename std::list<std::pair<Key, Value>>::iterator> map_;


extern lru_cache<int, page>* reference_cache;

auto student_get_page = [cfg](int id, page* p) {
    static lru_cache<int, page> student_impl(cfg.cache_capacity);
    if (!student_impl.try_get(id, p)) {
        slow_get_page(id, p);
        student_impl.put(id, *p);
    }
};

};