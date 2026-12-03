package adt

import (
	"encoding/gob"
	"encoding/json"
	"errors"
	"fmt"
	"io"
	"os"
	"path/filepath"
)

type record[T any] struct {
	Version int    `json:"version"`
	Kind    string `json:"kind"`
	Values  []T    `json:"values"`
}

const formatVersion = 1

func validateRecord(version int, got, want string) error {
	if version != formatVersion {
		return fmt.Errorf("unsupported format version %d", version)
	}
	if got != want {
		return fmt.Errorf("expected %q, got %q", want, got)
	}
	return nil
}

func writeFile(path string, encode func(io.Writer) error) error {
	file, err := os.CreateTemp(filepath.Dir(path), ".lr3-*.tmp")
	if err != nil {
		return err
	}
	temp := file.Name()
	defer os.Remove(temp)

	encodeErr := encode(file)
	closeErr := file.Close()
	if encodeErr != nil {
		return encodeErr
	}
	if closeErr != nil {
		return closeErr
	}
	return os.Rename(temp, path)
}

func saveText[T any](path, kind string, values []T) error {
	return writeFile(path, func(writer io.Writer) error {
		encoder := json.NewEncoder(writer)
		encoder.SetIndent("", "  ")
		return encoder.Encode(record[T]{Version: formatVersion, Kind: kind, Values: values})
	})
}

func loadText[T any](path, kind string) ([]T, error) {
	file, err := os.Open(path)
	if err != nil {
		return nil, err
	}
	defer file.Close()

	decoder := json.NewDecoder(file)
	decoder.DisallowUnknownFields()
	var data record[T]
	if err := decoder.Decode(&data); err != nil {
		return nil, err
	}
	if err := validateRecord(data.Version, data.Kind, kind); err != nil {
		return nil, err
	}
	if data.Values == nil {
		return nil, errors.New("record requires a values array")
	}

	var extra json.RawMessage
	if err := decoder.Decode(&extra); !errors.Is(err, io.EOF) {
		if err == nil {
			return nil, errors.New("unexpected data after the record")
		}
		return nil, err
	}
	return data.Values, nil
}

func (a *Array[T]) SaveText(path string) error {
	return saveText(path, "array", a.Values())
}

func (a *Array[T]) LoadText(path string) error {
	values, err := loadText[T](path, "array")
	if err != nil {
		return err
	}
	a.data = values
	return nil
}

func saveBinary[T any](path, kind string, values []T) error {
	return writeFile(path, func(writer io.Writer) error {
		return gob.NewEncoder(writer).Encode(record[T]{Version: formatVersion, Kind: kind, Values: values})
	})
}

func loadBinary[T any](path, kind string) ([]T, error) {
	file, err := os.Open(path)
	if err != nil {
		return nil, err
	}
	defer file.Close()

	decoder := gob.NewDecoder(file)
	var data record[T]
	if err := decoder.Decode(&data); err != nil {
		return nil, err
	}
	if err := validateRecord(data.Version, data.Kind, kind); err != nil {
		return nil, err
	}
	var extra record[T]
	if err := decoder.Decode(&extra); !errors.Is(err, io.EOF) {
		if err == nil {
			return nil, errors.New("unexpected data after the binary record")
		}
		return nil, err
	}
	return data.Values, nil
}

func (a *Array[T]) SaveBin(path string) error {
	return saveBinary(path, "array", a.data)
}

func (a *Array[T]) LoadBin(path string) error {
	values, err := loadBinary[T](path, "array")
	if err != nil {
		return err
	}
	a.data = values
	return nil
}

func (l *ForwardList[T]) SaveText(path string) error {
	return saveText(path, "forward-list", l.Values())
}

func (l *ForwardList[T]) LoadText(path string) error {
	return l.loadValues(path, loadText[T])
}

func (l *ForwardList[T]) SaveBin(path string) error {
	return saveBinary(path, "forward-list", l.Values())
}

func (l *ForwardList[T]) LoadBin(path string) error {
	return l.loadValues(path, loadBinary[T])
}

func (l *ForwardList[T]) loadValues(path string, read func(string, string) ([]T, error)) error {
	values, err := read(path, "forward-list")
	if err != nil {
		return err
	}
	var restored ForwardList[T]
	for _, value := range values {
		restored.PushBack(value)
	}
	*l = restored
	return nil
}

func (l *List[T]) SaveText(path string) error {
	return saveText(path, "list", l.Values())
}

func (l *List[T]) LoadText(path string) error {
	return l.loadValues(path, loadText[T])
}

func (l *List[T]) SaveBin(path string) error {
	return saveBinary(path, "list", l.Values())
}

func (l *List[T]) LoadBin(path string) error {
	return l.loadValues(path, loadBinary[T])
}

func (l *List[T]) loadValues(path string, read func(string, string) ([]T, error)) error {
	values, err := read(path, "list")
	if err != nil {
		return err
	}
	var restored List[T]
	for _, value := range values {
		restored.PushBack(value)
	}
	*l = restored
	return nil
}

func (s *Stack[T]) SaveText(path string) error {
	return saveText(path, "stack", s.Values())
}

func (s *Stack[T]) LoadText(path string) error {
	return s.loadValues(path, loadText[T])
}

func (s *Stack[T]) SaveBin(path string) error {
	return saveBinary(path, "stack", s.Values())
}

func (s *Stack[T]) LoadBin(path string) error {
	return s.loadValues(path, loadBinary[T])
}

func (s *Stack[T]) loadValues(path string, read func(string, string) ([]T, error)) error {
	values, err := read(path, "stack")
	if err != nil {
		return err
	}
	s.data = values
	return nil
}

func (q *Queue[T]) SaveText(path string) error {
	return saveText(path, "queue", q.Values())
}

func (q *Queue[T]) LoadText(path string) error {
	return q.loadValues(path, loadText[T])
}

func (q *Queue[T]) SaveBin(path string) error {
	return saveBinary(path, "queue", q.Values())
}

func (q *Queue[T]) LoadBin(path string) error {
	return q.loadValues(path, loadBinary[T])
}

func (q *Queue[T]) loadValues(path string, read func(string, string) ([]T, error)) error {
	values, err := read(path, "queue")
	if err != nil {
		return err
	}
	var restored Queue[T]
	for _, value := range values {
		restored.Push(value)
	}
	*q = restored
	return nil
}

func (h *HashTable) SaveText(path string) error {
	return saveText(path, "hash-table", h.Entries())
}

func (h *HashTable) LoadText(path string) error {
	return h.loadValues(path, loadText[Entry])
}

func (h *HashTable) SaveBin(path string) error {
	return saveBinary(path, "hash-table", h.Entries())
}

func (h *HashTable) LoadBin(path string) error {
	return h.loadValues(path, loadBinary[Entry])
}

func (h *HashTable) loadValues(path string, read func(string, string) ([]Entry, error)) error {
	entries, err := read(path, "hash-table")
	if err != nil {
		return err
	}
	var restored HashTable
	for _, entry := range entries {
		if !restored.Put(entry.Key, entry.Value) {
			return fmt.Errorf("duplicate hash table key %q", entry.Key)
		}
	}
	*h = restored
	return nil
}

func (t *CompleteBinaryTree) SaveText(path string) error {
	return saveText(path, "complete-binary-tree", t.Values())
}

func (t *CompleteBinaryTree) LoadText(path string) error {
	return t.loadValues(path, loadText[int])
}

func (t *CompleteBinaryTree) SaveBin(path string) error {
	return saveBinary(path, "complete-binary-tree", t.Values())
}

func (t *CompleteBinaryTree) LoadBin(path string) error {
	return t.loadValues(path, loadBinary[int])
}

func (t *CompleteBinaryTree) loadValues(path string, read func(string, string) ([]int, error)) error {
	values, err := read(path, "complete-binary-tree")
	if err != nil {
		return err
	}
	var restored CompleteBinaryTree
	for _, value := range values {
		restored.Insert(value)
	}
	*t = restored
	return nil
}
