package main

import (
	"flag"
	"fmt"
	"log"
	"os"
	"path/filepath"

	"lr3go/adt"
)

func runDemo(directory string) error {
	array := adt.NewArray(10, 20)
	if err := array.Insert(1, 15); err != nil {
		return err
	}
	fmt.Println("Array:", array.Values())

	var forward adt.ForwardList[string]
	forward.PushBack("first")
	forward.PushBack("last")
	fmt.Println("ForwardList:", forward.Values())

	var list adt.List[string]
	list.AddFront("last")
	list.AddFront("first")
	if err := list.Print(os.Stdout); err != nil {
		return err
	}

	var stack adt.Stack[int]
	stack.Push(2)
	stack.Push(5)
	top, _ := stack.Top()
	fmt.Println("Stack top:", top)

	var queue adt.Queue[int]
	queue.Push(1)
	queue.Push(2)
	first, _ := queue.Front()
	fmt.Println("Queue front:", first)

	var table adt.HashTable
	table.Put("name", "value")
	value, _ := table.Find("name")
	fmt.Printf("HashTable: name=%s\n", value)

	var tree adt.CompleteBinaryTree
	for i := 1; i <= 7; i++ {
		tree.Insert(i)
	}
	fmt.Println("CompleteBinaryTree:", tree.Values())

	if err := os.MkdirAll(directory, 0755); err != nil {
		return err
	}
	textPath := filepath.Join(directory, "go_demo.json")
	binaryPath := filepath.Join(directory, "go_demo.bin")
	if err := array.SaveText(textPath); err != nil {
		return err
	}
	if err := array.SaveBin(binaryPath); err != nil {
		return err
	}
	var fromText, fromBinary adt.Array[int]
	if err := fromText.LoadText(textPath); err != nil {
		return err
	}
	if err := fromBinary.LoadBin(binaryPath); err != nil {
		return err
	}
	fmt.Println("Array from JSON:", fromText.Values())
	fmt.Println("Array from binary:", fromBinary.Values())
	return nil
}

func main() {
	directory := flag.String("out-dir", "demo-data", "directory for serialization examples")
	flag.Parse()
	if err := runDemo(*directory); err != nil {
		log.Fatal(err)
	}
}
