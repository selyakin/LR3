package adt

import (
	"bytes"
	"encoding/gob"
	"os"
	"path/filepath"
	"testing"

	"github.com/stretchr/testify/require"
)

type fileStore interface {
	SaveText(string) error
	LoadText(string) error
	SaveBin(string) error
	LoadBin(string) error
}

func TestSerialization(t *testing.T) {
	values := []string{"первый", "", "строка\nс пробелами", "a\x00b"}
	array, arrayRestored := NewArray(values...), NewArray("stale")
	var forward, forwardRestored ForwardList[string]
	var list, listRestored List[string]
	var stack, stackRestored Stack[string]
	var queue, queueRestored Queue[string]
	for _, value := range values {
		forward.PushBack(value)
		list.AddBack(value)
		stack.Push(value)
		queue.Push(value)
	}
	forwardRestored.PushBack("stale")
	listRestored.AddBack("stale")
	stackRestored.Push("stale")
	queueRestored.Push("stale")

	var table, tableRestored HashTable
	table.Put("other", "value")
	table.Put("", "")
	tableRestored.Put("stale", "stale")
	var tree, treeRestored CompleteBinaryTree
	treeValues := []int{0, -10, 9, 0, 22}
	for _, value := range treeValues {
		tree.Insert(value)
	}
	treeRestored.Insert(-100)

	for _, test := range []struct {
		name           string
		source, target fileStore
		want           any
		got            func() any
	}{
		{"array", array, arrayRestored, values, func() any { return arrayRestored.Values() }},
		{"forward-list", &forward, &forwardRestored, values, func() any { return forwardRestored.Values() }},
		{"list", &list, &listRestored, values, func() any { return listRestored.values() }},
		{"stack", &stack, &stackRestored, values, func() any { return stackRestored.Values() }},
		{"queue", &queue, &queueRestored, values, func() any { return queueRestored.Values() }},
		{"hash-table", &table, &tableRestored, table.Entries(), func() any { return tableRestored.Entries() }},
		{"tree", &tree, &treeRestored, treeValues, func() any { return treeRestored.Values() }},
	} {
		for _, mode := range []struct {
			name string
			save func(fileStore, string) error
			load func(fileStore, string) error
		}{
			{"json", fileStore.SaveText, fileStore.LoadText},
			{"binary", fileStore.SaveBin, fileStore.LoadBin},
		} {
			t.Run(test.name+"/"+mode.name, func(t *testing.T) {
				path := filepath.Join(t.TempDir(), "values."+mode.name)
				require.NoError(t, mode.save(test.source, path))
				require.NoError(t, mode.load(test.target, path))
				require.Equal(t, test.want, test.got())

				data, err := os.ReadFile(path)
				require.NoError(t, err)
				require.Greater(t, len(data), 2)
				require.NoError(t, os.WriteFile(path, data[:len(data)/2], 0600))
				require.Error(t, mode.load(test.target, path))
				require.Equal(t, test.want, test.got())
			})
		}
	}

	top, ok := stackRestored.Pop()
	require.True(t, ok)
	require.Equal(t, values[len(values)-1], top)
	first, ok := queueRestored.Pop()
	require.True(t, ok)
	require.Equal(t, values[0], first)
	last, ok := listRestored.RemoveBack()
	require.True(t, ok)
	require.Equal(t, values[len(values)-1], last)
	require.True(t, treeRestored.IsComplete())
}

func TestInvalidTextRecordsKeepOldData(t *testing.T) {
	array := NewArray("keep")
	cases := []string{
		`{"version":2,"kind":"array","values":[]}`,
		`{"version":1,"kind":"list","values":[]}`,
		`{"version":1,"kind":"array","values":null}`,
		`{"version":1,"kind":"array","values":[5]}`,
		`{"version":1,"kind":"array","values":[],"extra":false}`,
		`{"version":1,"kind":"array","values":[]} {}`,
		`{"version":1,"kind":"array","values":[]} extra`,
	}
	directory := t.TempDir()
	path := filepath.Join(directory, "bad.json")
	for _, data := range cases {
		require.NoError(t, os.WriteFile(path, []byte(data), 0600))
		require.Error(t, array.LoadText(path), data)
		require.Equal(t, []string{"keep"}, array.Values())
	}
	require.Error(t, array.LoadText(filepath.Join(directory, "missing")))
	require.Error(t, array.SaveText(filepath.Join(directory, "missing", "array.json")))

	var table HashTable
	table.Put("old", "keep")
	duplicate := `{"version":1,"kind":"hash-table","values":[{"key":"a","value":"1"},{"key":"a","value":"2"}]}`
	require.NoError(t, os.WriteFile(path, []byte(duplicate), 0600))
	require.Error(t, table.LoadText(path))
	require.Equal(t, []Entry{{Key: "old", Value: "keep"}}, table.Entries())
}

func TestEmptyTextRecord(t *testing.T) {
	var empty Array[int]
	target := NewArray(9)
	path := filepath.Join(t.TempDir(), "empty.json")
	require.NoError(t, empty.SaveText(path))
	require.NoError(t, target.LoadText(path))
	require.Zero(t, target.Len())
}

func TestArrayBinarySerialization(t *testing.T) {
	array := NewArray(-10, 0, 3)
	path := filepath.Join(t.TempDir(), "array.gob")
	require.NoError(t, array.SaveBin(path))
	restored := NewArray(99)
	require.NoError(t, restored.LoadBin(path))
	require.Equal(t, array.Values(), restored.Values())

	data, err := os.ReadFile(path)
	require.NoError(t, err)
	require.NotEmpty(t, data)
	require.NoError(t, os.WriteFile(path, data[:len(data)-1], 0600))
	require.Error(t, restored.LoadBin(path))
	require.Equal(t, array.Values(), restored.Values())

	var buffer bytes.Buffer
	encoder := gob.NewEncoder(&buffer)
	require.NoError(t, encoder.Encode(record[int]{Version: 1, Kind: "array", Values: []int{7}}))
	require.NoError(t, encoder.Encode("extra"))
	require.NoError(t, os.WriteFile(path, buffer.Bytes(), 0600))
	require.Error(t, restored.LoadBin(path))
	require.Equal(t, array.Values(), restored.Values())
}
