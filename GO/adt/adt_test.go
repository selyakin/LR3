package adt

import (
	"bytes"
	"fmt"
	"testing"

	"github.com/stretchr/testify/require"
)

func TestArray(t *testing.T) {
	source := []string{"a", "c"}
	array := NewArray(source...)
	source[0] = "changed"
	array.Reserve(16)
	array.Reserve(1)
	require.GreaterOrEqual(t, cap(array.data), 16)

	require.NoError(t, array.Insert(1, "b"))
	require.NoError(t, array.Insert(3, "d"))
	array.Push("last")
	require.NoError(t, array.Delete(4))
	require.NoError(t, array.Set(0, "A"))
	require.Equal(t, []string{"A", "b", "c", "d"}, array.Values())
	got, err := array.Get(0)
	require.NoError(t, err)
	require.Equal(t, "A", got)
	require.Equal(t, 4, array.Len())

	for _, index := range []int{-1, array.Len() + 1} {
		_, err := array.Get(index)
		require.ErrorIs(t, err, ErrIndex)
		require.ErrorIs(t, array.Insert(index, "x"), ErrIndex)
		require.ErrorIs(t, array.Set(index, "x"), ErrIndex)
		require.ErrorIs(t, array.Delete(index), ErrIndex)
	}
	snapshot := array.Values()
	snapshot[0] = "outside"
	require.Equal(t, "A", array.Values()[0])
	array.Clear()
	require.Zero(t, array.Len())
}

func TestLists(t *testing.T) {
	var l ForwardList[string]
	_, ok := l.PopFront()
	require.False(t, ok)
	_, ok = l.PopBack()
	require.False(t, ok)

	l.PushFront("middle")
	l.PushFront("front")
	l.PushBack("end")
	require.Equal(t, []string{"front", "middle", "end"}, l.Values())
	require.True(t, l.Contains("middle"))
	require.False(t, l.Contains("absent"))
	value, ok := l.PopBack()
	require.True(t, ok)
	require.Equal(t, "end", value)
	value, ok = l.PopFront()
	require.True(t, ok)
	require.Equal(t, "front", value)
	value, ok = l.PopBack()
	require.True(t, ok)
	require.Equal(t, "middle", value)
	require.Zero(t, l.Len())

	for _, value := range []string{"x", "a", "x", "b", "x"} {
		l.PushBack(value)
	}
	require.Equal(t, 3, l.RemoveByValue("x"))
	require.Equal(t, []string{"a", "b"}, l.Values())
	require.Zero(t, l.RemoveByValue("x"))
	require.Equal(t, 1, l.RemoveByValue("a"))
	require.Equal(t, 1, l.RemoveByValue("b"))
	require.Zero(t, l.Len())
	l.PushBack("again")
	require.Equal(t, []string{"again"}, l.Values())
	l.Clear()
	require.Empty(t, l.Values())
}

func TestDoublyLinkedList(t *testing.T) {
	var l List[string]
	_, ok := l.RemoveFront()
	require.False(t, ok)
	_, ok = l.RemoveBack()
	require.False(t, ok)

	l.AddFront("middle")
	l.AddFront("front")
	l.AddBack("end")
	require.Equal(t, []string{"front", "middle", "end"}, l.values())
	require.True(t, l.Contain("middle"))
	require.False(t, l.Contain("absent"))
	value, ok := l.RemoveBack()
	require.True(t, ok)
	require.Equal(t, "end", value)
	value, ok = l.RemoveFront()
	require.True(t, ok)
	require.Equal(t, "front", value)
	value, ok = l.RemoveBack()
	require.True(t, ok)
	require.Equal(t, "middle", value)
	require.Zero(t, l.size)

	for _, value := range []string{"x", "a", "x", "b", "x"} {
		l.AddBack(value)
	}
	require.Equal(t, 3, l.RemoveByValue("x"))
	require.Equal(t, []string{"a", "b"}, l.values())
	require.Zero(t, l.RemoveByValue("x"))
	require.Equal(t, 1, l.RemoveByValue("a"))
	require.Equal(t, 1, l.RemoveByValue("b"))
	require.Zero(t, l.size)
	l.AddBack("again")
	require.Equal(t, []string{"again"}, l.values())
	l.Clear()
	require.Empty(t, l.values())
}

func TestForwardListNodeOperations(t *testing.T) {
	var list, other ForwardList[int]
	require.True(t, list.Empty())
	require.Nil(t, list.Head())
	list.PushBack(2)
	anchor := list.Find(2)
	require.Same(t, list.Head(), anchor)
	require.True(t, list.InsertBefore(anchor, 1))
	require.True(t, list.InsertAfter(anchor, 3))
	require.Equal(t, []int{1, 2, 3}, list.Values())

	stale := anchor.Next()
	value, ok := list.RemoveAfter(anchor)
	require.True(t, ok)
	require.Equal(t, 3, value)
	value, ok = list.RemoveBefore(anchor)
	require.True(t, ok)
	require.Equal(t, 1, value)
	require.False(t, list.InsertAfter(stale, 4))
	_, ok = list.RemoveBefore(anchor)
	require.False(t, ok)

	cloned := list.Clone()
	cloned.Head().SetValue(7)
	require.Equal(t, 2, anchor.Value())
	other.PushBack(9)
	require.False(t, list.InsertBefore(other.Head(), 0))
	list.Swap(&other)
	require.Equal(t, []int{9}, list.Values())
	require.True(t, other.InsertAfter(anchor, 4))
	require.Equal(t, 2, other.Len())
	var out bytes.Buffer
	require.NoError(t, other.Print(&out))
	require.Equal(t, "SLL: 2 4 \n", out.String())
}

func TestListNodeOperations(t *testing.T) {
	var list, other List[int]
	require.True(t, list.IsEmpty())
	require.Nil(t, list.GetTail())
	list.AddBack(2)
	anchor := list.Find(2)
	require.True(t, list.AddPre(anchor, 1))
	require.True(t, list.AddPost(anchor, 3))
	require.Same(t, anchor, list.GetHead().Next())
	require.Same(t, anchor, list.GetTail().Prev())
	require.Equal(t, []int{1, 2, 3}, list.values())

	stale := list.GetHead()
	value, ok := list.RemovePre(anchor)
	require.True(t, ok)
	require.Equal(t, 1, value)
	value, ok = list.RemovePost(anchor)
	require.True(t, ok)
	require.Equal(t, 3, value)
	require.Same(t, list.GetHead(), list.GetTail())
	require.Nil(t, anchor.Prev())
	require.Nil(t, anchor.Next())
	require.False(t, list.AddPost(stale, 4))
	_, ok = list.RemovePost(anchor)
	require.False(t, ok)

	cloned := list.Clone()
	cloned.GetTail().SetValue(7)
	require.Equal(t, 2, anchor.Value())
	other.AddBack(9)
	require.False(t, list.AddPre(other.GetTail(), 0))
	list.Swap(&other)
	require.Equal(t, []int{9}, list.values())
	require.True(t, other.AddPre(anchor, 4))
	require.Equal(t, 2, other.size)
	var out bytes.Buffer
	require.NoError(t, other.Print(&out))
	require.Equal(t, "DLL: 4 2 \n", out.String())
}

func TestStackLIFO(t *testing.T) {
	var stack Stack[int]
	_, ok := stack.Pop()
	require.False(t, ok)
	stack.Push(31)
	stack.Push(20)
	value, ok := stack.Top()
	require.True(t, ok)
	require.Equal(t, 20, value)
	require.Equal(t, 2, stack.Len())
	require.Equal(t, []int{31, 20}, stack.Values())
	for _, expected := range []int{20, 31} {
		value, ok := stack.Pop()
		require.True(t, ok)
		require.Equal(t, expected, value)
	}
	require.True(t, stack.Empty())
	stack.Push(1)
	stack.Clear()
	require.True(t, stack.Empty())
}

func TestQueueFIFO(t *testing.T) {
	var queue Queue[int]
	_, ok := queue.Pop()
	require.False(t, ok)
	queue.Push(1)
	queue.Push(2)
	require.Equal(t, 2, queue.Len())
	require.Equal(t, []int{1, 2}, queue.Values())
	first, ok := queue.Front()
	require.True(t, ok)
	require.Equal(t, 1, first)
	for _, expected := range []int{1, 2} {
		value, ok := queue.Pop()
		require.True(t, ok)
		require.Equal(t, expected, value)
	}
	require.True(t, queue.Empty())
	queue.Push(3)
	require.Equal(t, []int{3}, queue.Values())
	queue.Clear()
	require.True(t, queue.Empty())
}

func TestHashTableCollisionsAndGrowth(t *testing.T) {
	var table HashTable
	require.False(t, table.Delete("missing"))
	_, ok := table.Find("missing")
	require.False(t, ok)

	keys := []string{"seed"}
	bucket := hashString(keys[0]) % 8
	for i := 0; len(keys) < 4; i++ {
		key := fmt.Sprintf("collision-%d", i)
		if hashString(key)%8 == bucket {
			keys = append(keys, key)
		}
	}
	for _, key := range keys {
		require.True(t, table.Put(key, key))
	}
	require.False(t, table.Put(keys[0], "updated"))
	require.True(t, table.Delete(keys[1]))
	require.False(t, table.Delete(keys[1]))
	value, ok := table.Find(keys[0])
	require.True(t, ok)
	require.Equal(t, "updated", value)
	require.Equal(t, 3, table.Len())

	oldSize := table.Capacity()
	for i := 0; i < 80; i++ {
		key := fmt.Sprintf("key-%d", i)
		require.True(t, table.Put(key, key))
	}
	require.Greater(t, table.Capacity(), oldSize)
	require.Equal(t, 83, table.Len())
	require.Len(t, table.Entries(), 83)
	for i := 0; i < 80; i++ {
		key := fmt.Sprintf("key-%d", i)
		value, ok := table.Find(key)
		require.True(t, ok)
		require.Equal(t, key, value)
	}
	table.Clear()
	require.Zero(t, table.Len())
	require.Empty(t, table.Entries())
}

func TestCompleteBinaryTree(t *testing.T) {
	var tree CompleteBinaryTree
	require.True(t, tree.IsComplete())
	require.Empty(t, tree.Values())
	require.False(t, tree.Find(15))
	values := []int{7, -4, 10, 0, 7, 42, 18, 12}
	for _, value := range values {
		tree.Insert(value)
		require.True(t, tree.IsComplete())
	}
	require.Equal(t, values, tree.Values())
	require.Equal(t, len(values), tree.Len())
	require.True(t, tree.Find(18))
	require.False(t, tree.Find(15))
	tree.Clear()
	require.Zero(t, tree.Len())
	require.True(t, tree.IsComplete())

	incomplete := CompleteBinaryTree{root: &treeNode{right: &treeNode{value: 5}}}
	require.False(t, incomplete.IsComplete())
}
