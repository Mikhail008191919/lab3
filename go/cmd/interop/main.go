package main

import (
	"fmt"
	"lr3/ds"
	"os"
	"path/filepath"
	"reflect"
)

type persistent[V any] interface {
	Save(string, bool) error
	Load(string, bool) error
	Values() []V
}
type item[V any] struct {
	name string
	obj  persistent[V]
	add  func(V)
}

func runItems[V any](items []item[V], samples []V, mode, input, output string) error {
	for _, x := range items {
		for _, v := range samples {
			x.add(v)
		}
		expected := x.obj.Values()
		for _, bin := range []bool{false, true} {
			ext := ".txt"
			if bin {
				ext = ".bin"
			}
			name := x.name + ext
			if mode != "write" {
				if err := x.obj.Load(filepath.Join(input, name), bin); err != nil {
					return err
				}
				if !reflect.DeepEqual(expected, x.obj.Values()) {
					return fmt.Errorf("mismatch: %s", x.name)
				}
			}
			if err := x.obj.Save(filepath.Join(output, name), bin); err != nil {
				return err
			}
		}
	}
	return nil
}
func run() error {
	if len(os.Args) != 4 {
		return fmt.Errorf("usage: interop write/read input_dir output_dir")
	}
	mode, input, output := os.Args[1], os.Args[2], os.Args[3]
	if err := os.MkdirAll(output, 0700); err != nil {
		return err
	}
	a, s, d, st, q := &ds.StringArray{}, &ds.SinglyList{}, &ds.DoublyList{}, &ds.StackDS{}, &ds.QueueDS{}
	strings := []item[string]{{"StringArray", a, a.PushBack}, {"SinglyList", s, s.PushBack}, {"DoublyList", d, d.PushBack}, {"StackDS", st, st.Push}, {"QueueDS", q, q.Push}}
	if err := runItems(strings, []string{"", "два слова", "quote\"slash\\", "line\nnext", "nul\x00byte", "123"}, mode, input, output); err != nil {
		return err
	}
	tr, ch, cu := &ds.Tree{}, &ds.ChainTable{}, &ds.Cuckoo{}
	var addError error
	numbers := []item[int32]{{"Tree", tr, tr.Insert}, {"ChainTable", ch, ch.Add}, {"Cuckoo", cu, func(v int32) {
		if err := cu.Add(v); err != nil {
			addError = err
		}
	}}}
	if err := runItems(numbers, []int32{-2147483648, 0, 2147483647, -8}, mode, input, output); err != nil {
		return err
	}
	if addError != nil {
		return addError
	}
	fmt.Println("Go: 8 structures x 2 formats OK")
	return nil
}
func main() {
	if err := run(); err != nil {
		fmt.Fprintln(os.Stderr, err)
		os.Exit(1)
	}
}
