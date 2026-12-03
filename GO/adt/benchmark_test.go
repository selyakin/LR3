package adt

import (
	"fmt"
	"runtime"
	"strconv"
	"testing"
)

func BenchmarkStructures(b *testing.B) {
	cases := []struct {
		name string
		run  func(int)
	}{
		{"Array/Push", func(count int) {
			var array Array[int]
			for i := 0; i < count; i++ {
				array.Push(i)
			}
			runtime.KeepAlive(array)
		}},
		{"ForwardList/PushBack", func(count int) {
			var list ForwardList[int]
			for i := 0; i < count; i++ {
				list.PushBack(i)
			}
			runtime.KeepAlive(list)
		}},
		{"List/PushBack", func(count int) {
			var list List[int]
			for i := 0; i < count; i++ {
				list.PushBack(i)
			}
			runtime.KeepAlive(list)
		}},
		{"Stack/PushPop", func(count int) {
			var stack Stack[int]
			for i := 0; i < count; i++ {
				stack.Push(i)
			}
			for i := 0; i < count; i++ {
				value, _ := stack.Pop()
				runtime.KeepAlive(value)
			}
		}},
		{"Queue/PushPop", func(count int) {
			var queue Queue[int]
			for i := 0; i < count; i++ {
				queue.Push(i)
			}
			for i := 0; i < count; i++ {
				value, _ := queue.Pop()
				runtime.KeepAlive(value)
			}
		}},
		{"Tree/Insert", func(count int) {
			var tree CompleteBinaryTree
			for i := 0; i < count; i++ {
				tree.Insert(i)
			}
			runtime.KeepAlive(tree)
		}},
	}
	for _, test := range cases {
		for _, count := range []int{1000, 10000, 100000} {
			b.Run(fmt.Sprintf("%s/%d", test.name, count), func(b *testing.B) {
				for i := 0; i < b.N; i++ {
					test.run(count)
				}
			})
		}
	}
}

func BenchmarkHashTable(b *testing.B) {
	for _, count := range []int{1000, 10000, 100000} {
		keys := make([]string, count)
		misses := make([]string, count)
		for i := range keys {
			keys[i] = strconv.Itoa(i)
			misses[i] = "missing-" + keys[i]
		}

		b.Run(fmt.Sprintf("Put/%d", count), func(b *testing.B) {
			for i := 0; i < b.N; i++ {
				var table HashTable
				for _, key := range keys {
					table.Put(key, key)
				}
				runtime.KeepAlive(table)
			}
		})

		var table HashTable
		for _, key := range keys {
			table.Put(key, key)
		}
		for _, test := range []struct {
			name    string
			queries []string
		}{{"FindHit", keys}, {"FindMiss", misses}} {
			b.Run(fmt.Sprintf("%s/%d", test.name, count), func(b *testing.B) {
				for i := 0; i < b.N; i++ {
					for _, key := range test.queries {
						value, ok := table.Find(key)
						runtime.KeepAlive(value)
						runtime.KeepAlive(ok)
					}
				}
			})
		}
	}
}
