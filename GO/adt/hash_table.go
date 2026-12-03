package adt

import "sort"

type Entry struct {
	Key   string `json:"key"`
	Value string `json:"value"`
}

type hashNode struct {
	entry Entry
	next  *hashNode
}

type HashTable struct {
	buckets []*hashNode
	size    int
}

func hashString(key string) uint64 {
	hash := uint64(14695981039346656037)
	for i := 0; i < len(key); i++ {
		hash = (hash ^ uint64(key[i])) * 1099511628211
	}
	return hash
}

func (h *HashTable) Len() int { return h.size }

func (h *HashTable) Capacity() int { return len(h.buckets) }

func (h *HashTable) lookup(key string, hash uint64) *hashNode {
	if len(h.buckets) == 0 {
		return nil
	}
	for node := h.buckets[hash%uint64(len(h.buckets))]; node != nil; node = node.next {
		if node.entry.Key == key {
			return node
		}
	}
	return nil
}

func (h *HashTable) Find(key string) (string, bool) {
	node := h.lookup(key, hashString(key))
	if node == nil {
		return "", false
	}
	return node.entry.Value, true
}

func (h *HashTable) Put(key, value string) bool {
	hash := hashString(key)
	if node := h.lookup(key, hash); node != nil {
		node.entry.Value = value
		return false
	}
	if h.size == len(h.buckets) {
		h.grow()
	}
	index := hash % uint64(len(h.buckets))
	h.buckets[index] = &hashNode{entry: Entry{Key: key, Value: value}, next: h.buckets[index]}
	h.size++
	return true
}

func (h *HashTable) Delete(key string) bool {
	if len(h.buckets) == 0 {
		return false
	}
	index := hashString(key) % uint64(len(h.buckets))
	for link := &h.buckets[index]; *link != nil; link = &(*link).next {
		if (*link).entry.Key == key {
			*link = (*link).next
			h.size--
			return true
		}
	}
	return false
}

func (h *HashTable) grow() {
	size := len(h.buckets) * 2
	if size == 0 {
		size = 8
	}
	buckets := make([]*hashNode, size)
	for _, node := range h.buckets {
		for node != nil {
			next := node.next
			index := hashString(node.entry.Key) % uint64(size)
			node.next = buckets[index]
			buckets[index] = node
			node = next
		}
	}
	h.buckets = buckets
}

func (h *HashTable) Entries() []Entry {
	entries := make([]Entry, 0, h.size)
	for _, node := range h.buckets {
		for ; node != nil; node = node.next {
			entries = append(entries, node.entry)
		}
	}
	sort.Slice(entries, func(i, j int) bool { return entries[i].Key < entries[j].Key })
	return entries
}

func (h *HashTable) Clear() { *h = HashTable{} }
