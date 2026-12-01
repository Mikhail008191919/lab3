package ds

import (
	"fmt"
	"strconv"
	"testing"
)

var result string

func BenchmarkStructures(b *testing.B) {
	for _, n := range []int{100, 1000, 10000} {
		keys := make([]string, n)
		for i := range keys {
			keys[i] = strconv.Itoa(i)
		}
		b.Run(fmt.Sprintf("Array/%d", n), func(b *testing.B) {
			for k := 0; k < b.N; k++ {
				var a StringArray
				for i := 0; i < n; i++ {
					a.PushBack(keys[i])
				}
				result, _ = a.Get(n - 1)
			}
		})
		b.Run(fmt.Sprintf("Singly/%d", n), func(b *testing.B) {
			for k := 0; k < b.N; k++ {
				var a SinglyList
				for i := 0; i < n; i++ {
					a.PushBack(keys[i])
				}
				for a.PopBack() {
				}
			}
		})
		b.Run(fmt.Sprintf("Doubly/%d", n), func(b *testing.B) {
			for k := 0; k < b.N; k++ {
				var a DoublyList
				for i := 0; i < n; i++ {
					a.PushBack(keys[i])
				}
				for a.PopBack() {
				}
			}
		})
		b.Run(fmt.Sprintf("Stack/%d", n), func(b *testing.B) {
			for k := 0; k < b.N; k++ {
				var a StackDS
				for i := 0; i < n; i++ {
					a.Push(keys[i])
				}
				for !a.Empty() {
					result, _ = a.Pop()
				}
			}
		})
		b.Run(fmt.Sprintf("Queue/%d", n), func(b *testing.B) {
			for k := 0; k < b.N; k++ {
				var a QueueDS
				for i := 0; i < n; i++ {
					a.Push(keys[i])
				}
				for !a.Empty() {
					result, _ = a.Pop()
				}
			}
		})
		b.Run(fmt.Sprintf("Chain/%d", n), func(b *testing.B) {
			for k := 0; k < b.N; k++ {
				a, err := NewChainTable(n*2 + 1)
				if err != nil {
					b.Fatal(err)
				}
				for i := 0; i < n; i++ {
					a.Add(int32(i))
				}
			}
		})
		b.Run(fmt.Sprintf("Cuckoo/%d", n), func(b *testing.B) {
			for k := 0; k < b.N; k++ {
				a := NewCuckoo(n*2 + 1)
				for i := 0; i < n; i++ {
					if err := a.Add(int32(i)); err != nil {
						b.Fatal(err)
					}
				}
			}
		})
		b.Run(fmt.Sprintf("Tree/%d", n), func(b *testing.B) {
			for k := 0; k < b.N; k++ {
				var a Tree
				for i := 0; i < n; i++ {
					a.Insert(int32(i))
				}
			}
		})
	}
}

var found bool

func BenchmarkSeparateOperations(b *testing.B) {
	for _, n := range []int{100, 1000, 10000} {
		keys := make([]string, n)
		for i := range keys {
			keys[i] = strconv.Itoa(i)
		}
		b.Run(fmt.Sprintf("SinglyPush/%d", n), func(b *testing.B) {
			for k := 0; k < b.N; k++ {
				var a SinglyList
				for i := 0; i < n; i++ {
					a.PushBack(keys[i])
				}
				result, _ = a.Get(n - 1)
			}
		})
		b.Run(fmt.Sprintf("DoublyPush/%d", n), func(b *testing.B) {
			for k := 0; k < b.N; k++ {
				var a DoublyList
				for i := 0; i < n; i++ {
					a.PushBack(keys[i])
				}
				result, _ = a.Get(n - 1)
			}
		})
		b.Run(fmt.Sprintf("SinglyPop/%d", n), func(b *testing.B) {
			for k := 0; k < b.N; k++ {
				b.StopTimer()
				var a SinglyList
				for i := 0; i < n; i++ {
					a.PushBack(keys[i])
				}
				b.StartTimer()
				for i := 0; i < n; i++ {
					found = a.PopBack()
				}
			}
		})
		b.Run(fmt.Sprintf("DoublyPop/%d", n), func(b *testing.B) {
			for k := 0; k < b.N; k++ {
				b.StopTimer()
				var a DoublyList
				for i := 0; i < n; i++ {
					a.PushBack(keys[i])
				}
				b.StartTimer()
				for i := 0; i < n; i++ {
					found = a.PopBack()
				}
			}
		})
		b.Run(fmt.Sprintf("ArrayInsertFront/%d", n), func(b *testing.B) {
			for k := 0; k < b.N; k++ {
				var a StringArray
				for i := 0; i < n; i++ {
					a.Insert(0, keys[i])
				}
				result, _ = a.Get(0)
			}
		})
		b.Run(fmt.Sprintf("ChainSearch/%d", n), func(b *testing.B) {
			a, err := NewChainTable(2*n + 1)
			if err != nil {
				b.Fatal(err)
			}
			for i := 0; i < n; i++ {
				a.Add(int32(i))
			}
			b.ResetTimer()
			for k := 0; k < b.N; k++ {
				for i := 0; i < n; i++ {
					found = a.Has(int32(i))
					found = a.Has(int32(-i - 1))
				}
			}
		})
		b.Run(fmt.Sprintf("CuckooSearch/%d", n), func(b *testing.B) {
			a := NewCuckoo(2*n + 1)
			for i := 0; i < n; i++ {
				if err := a.Add(int32(i)); err != nil {
					b.Fatal(err)
				}
			}
			b.ResetTimer()
			for k := 0; k < b.N; k++ {
				for i := 0; i < n; i++ {
					found = a.Has(int32(i))
					found = a.Has(int32(-i - 1))
				}
			}
		})
		b.Run(fmt.Sprintf("TreeSearch/%d", n), func(b *testing.B) {
			var a Tree
			for i := 0; i < n; i++ {
				a.Insert(int32(i))
			}
			b.ResetTimer()
			for k := 0; k < b.N; k++ {
				found = a.Search(int32(n - 1))
				found = a.Search(-1)
			}
		})
	}
}
