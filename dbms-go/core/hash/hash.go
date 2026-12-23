// Пакет hash — хеш-таблица с цепочками (команды на букву H).

package hash

import (
	"dbms-go/core/common"
)

type HNode struct {
	key   string
	value string
	next  *HNode
}

type Hash struct {
	buckets []*HNode
	size    int
}

func hashFunc(key string, capacity int) int {
	h := 0
	for i := 0; i < len(key); i++ {
		h = (h*31 + int(key[i])) % capacity
	}
	return h
}

// Увеличить таблицу в 2 раза и разложить узлы заново
func rehash(h *Hash) {
	newCap := 8
	if len(h.buckets) > 0 {
		newCap = len(h.buckets) * 2
	}
	newBuckets := make([]*HNode, newCap)
	for _, cur := range h.buckets {
		for cur != nil {
			next := cur.next
			idx := hashFunc(cur.key, newCap)
			cur.next = newBuckets[idx]
			newBuckets[idx] = cur
			cur = next
		}
	}
	h.buckets = newBuckets
}

func findNode(h *Hash, key string) *HNode {
	if len(h.buckets) == 0 {
		return nil
	}
	for cur := h.buckets[hashFunc(key, len(h.buckets))]; cur != nil; cur = cur.next {
		if cur.key == key {
			return cur
		}
	}
	return nil
}

// O(1) в среднем
func set(h *Hash, key, value string) {
	if key == "" {
		common.Fail("ключ не может быть пустым")
	}
	if found := findNode(h, key); found != nil {
		found.value = value
		return
	}
	if h.size >= len(h.buckets) {
		rehash(h)
	}
	idx := hashFunc(key, len(h.buckets))
	h.buckets[idx] = &HNode{key: key, value: value, next: h.buckets[idx]}
	h.size++
}

func get(h *Hash, key string) string {
	node := findNode(h, key)
	if node == nil {
		common.Fail("ключ " + key + " не найден")
	}
	return node.value
}

func contains(h *Hash, key string) bool {
	return findNode(h, key) != nil
}

func remove(h *Hash, key string) string {
	if len(h.buckets) == 0 {
		common.Fail("ключ " + key + " не найден")
	}
	idx := hashFunc(key, len(h.buckets))
	var prev *HNode
	for cur := h.buckets[idx]; cur != nil; cur = cur.next {
		if cur.key == key {
			if prev == nil {
				h.buckets[idx] = cur.next
			} else {
				prev.next = cur.next
			}
			h.size--
			return cur.value
		}
		prev = cur
	}
	common.Fail("ключ " + key + " не найден")
	return ""
}

// {a: 1, b: 2}
func toString(h *Hash) string {
	result := "{"
	for _, cur := range h.buckets {
		for ; cur != nil; cur = cur.next {
			if result != "{" {
				result += ", "
			}
			result += cur.key + ": " + cur.value
		}
	}
	return result + "}"
}

// a 1 b 2
func toText(h *Hash) string {
	result := ""
	for _, cur := range h.buckets {
		for ; cur != nil; cur = cur.next {
			if result != "" {
				result += " "
			}
			result += cur.key + " " + cur.value
		}
	}
	return result
}
