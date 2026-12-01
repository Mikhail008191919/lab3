package ds

import (
	"github.com/stretchr/testify/assert"
	"github.com/stretchr/testify/require"
	"math"
	"math/rand"
	"os"
	"path/filepath"
	"sort"
	"strconv"
	"testing"
)

func TestArray(t *testing.T) {
	var a StringArray
	assert.Zero(t, a.Length())
	_, ok := a.Get(0)
	assert.False(t, ok)
	assert.False(t, a.Set(-1, "1"))
	assert.False(t, a.Remove(0))
	assert.False(t, a.Insert(1, "1"))
	for i := 0; i < 100; i++ {
		a.PushBack(strconv.Itoa(i))
	}
	assert.Equal(t, 100, a.Length())
	assert.True(t, a.Insert(0, "-1"))
	assert.True(t, a.Insert(a.Length(), "999"))
	assert.True(t, a.Set(1, "777"))
	v, ok := a.Get(1)
	assert.True(t, ok)
	assert.Equal(t, strconv.Itoa(777), v)
	assert.True(t, a.Remove(0))
	assert.False(t, a.GetBadIndexForTest())
	var b StringArray
	for i := 0; i < 20; i++ {
		assert.True(t, b.Insert(0, strconv.Itoa(i)))
	}
}

// helper remains in the test file, not in the production API.
func (a *StringArray) GetBadIndexForTest() bool { _, ok := a.Get(a.Length()); return ok }
func TestArrayRandom(t *testing.T) {
	var a StringArray
	ref := []string{}
	rng := rand.New(rand.NewSource(42))
	for k := 0; k < 1200; k++ {
		i := rng.Intn(len(ref) + 1)
		v := strconv.Itoa(int(rng.Int31n(1000)))
		if rng.Intn(2) == 0 {
			require.True(t, a.Insert(i, v))
			ref = append(ref, "")
			copy(ref[i+1:], ref[i:])
			ref[i] = v
		} else if i < len(ref) {
			require.True(t, a.Remove(i))
			ref = append(ref[:i], ref[i+1:]...)
		}
		require.Equal(t, ref, a.Values())
	}
}

type list interface {
	PushFront(string)
	PushBack(string)
	PopFront() bool
	PopBack() bool
	InsertBefore(string, string) bool
	InsertAfter(string, string) bool
	EraseBefore(string) bool
	EraseAfter(string) bool
	RemoveValue(string) bool
	Contains(string) bool
	Get(int) (string, bool)
	Length() int
	Values() []string
}

func TestLists(t *testing.T) {
	for name, a := range map[string]list{"singly": &SinglyList{}, "doubly": &DoublyList{}} {
		t.Run(name, func(t *testing.T) {
			assert.False(t, a.PopFront())
			assert.False(t, a.PopBack())
			assert.False(t, a.RemoveValue("1"))
			assert.False(t, a.InsertBefore("1", "0"))
			assert.False(t, a.InsertAfter("1", "0"))
			assert.False(t, a.EraseBefore("1"))
			assert.False(t, a.EraseAfter("1"))
			_, ok := a.Get(0)
			assert.False(t, ok)
			a.PushFront("2")
			a.PushFront("1")
			a.PushBack("3")
			a.PushBack("4")
			assert.Equal(t, 4, a.Length())
			v, ok := a.Get(2)
			assert.True(t, ok)
			assert.Equal(t, strconv.Itoa(3), v)
			assert.True(t, a.Contains("4"))
			assert.False(t, a.Contains("99"))
			assert.True(t, a.InsertBefore("1", "0"))
			assert.True(t, a.InsertBefore("3", "20"))
			assert.True(t, a.InsertAfter("4", "5"))
			assert.True(t, a.InsertAfter("2", "10"))
			assert.False(t, a.InsertBefore("99", "0"))
			assert.False(t, a.InsertAfter("99", "0"))
			assert.False(t, a.EraseBefore("0"))
			assert.False(t, a.EraseBefore("99"))
			assert.False(t, a.EraseAfter("5"))
			assert.False(t, a.EraseAfter("99"))
			assert.True(t, a.EraseBefore("1"))
			assert.True(t, a.EraseBefore("3"))
			assert.True(t, a.EraseAfter("4"))
			assert.True(t, a.EraseAfter("2"))
			assert.Equal(t, []string{"1", "2", "3", "4"}, a.Values())
			assert.True(t, a.RemoveValue("1"))
			assert.True(t, a.RemoveValue("4"))
			assert.False(t, a.RemoveValue("99"))
			assert.True(t, a.PopBack())
			assert.True(t, a.PopFront())
			assert.Zero(t, a.Length())
			a.PushBack("8")
			assert.True(t, a.PopBack())
			a.PushFront("9")
			assert.True(t, a.RemoveValue("9"))
			rng := rand.New(rand.NewSource(99))
			ref := []string{}
			for k := 0; k < 1000; k++ {
				v := strconv.Itoa(int(rng.Int31n(30)))
				switch rng.Intn(4) {
				case 0:
					a.PushFront(v)
					ref = append([]string{v}, ref...)
				case 1:
					a.PushBack(v)
					ref = append(ref, v)
				case 2:
					assert.Equal(t, len(ref) > 0, a.PopBack())
					if len(ref) > 0 {
						ref = ref[:len(ref)-1]
					}
				case 3:
					assert.Equal(t, len(ref) > 0, a.PopFront())
					if len(ref) > 0 {
						ref = ref[1:]
					}
				}
				require.Equal(t, ref, a.Values())
			}
		})
	}
}
func TestReverse(t *testing.T) {
	var a DoublyList
	assert.Empty(t, a.Reverse())
	a.PushBack("1")
	a.PushBack("2")
	assert.Equal(t, []string{"2", "1"}, a.Reverse())
}
func TestStackQueue(t *testing.T) {
	var s StackDS
	var q QueueDS
	assert.True(t, s.Empty())
	assert.True(t, q.Empty())
	_, ok := s.Pop()
	assert.False(t, ok)
	_, ok = q.Pop()
	assert.False(t, ok)
	for i := 0; i < 100; i++ {
		s.Push(strconv.Itoa(i))
		q.Push(strconv.Itoa(i))
	}
	assert.False(t, s.Empty())
	assert.False(t, q.Empty())
	assert.Len(t, s.Values(), 100)
	assert.Len(t, q.Values(), 100)
	for i := 0; i < 100; i++ {
		v, ok := s.Pop()
		require.True(t, ok)
		assert.Equal(t, strconv.Itoa(99-i), v)
		v, ok = q.Pop()
		require.True(t, ok)
		assert.Equal(t, strconv.Itoa(i), v)
	}
	assert.True(t, s.Empty())
	assert.True(t, q.Empty())
	q.Push("9")
	v, ok := q.Pop()
	assert.True(t, ok)
	assert.Equal(t, strconv.Itoa(9), v)
}
func TestTree(t *testing.T) {
	var a Tree
	assert.True(t, a.IsComplete())
	assert.False(t, a.Search(1))
	assert.Empty(t, a.Values())
	for i := 0; i < 40; i++ {
		a.Insert(int32(i))
		assert.True(t, a.IsComplete())
	}
	for i := 0; i < 40; i++ {
		assert.True(t, a.Search(int32(i)))
	}
	assert.False(t, a.Search(50))
	assert.Len(t, a.Values(), 40)
	// Internal malformed trees exercise the actual completeness predicate.
	b := Tree{root: &treeNode{right: &treeNode{value: 1}}}
	assert.False(t, b.IsComplete())
	b = Tree{root: &treeNode{left: &treeNode{left: &treeNode{}}}}
	assert.False(t, b.IsComplete())
}
func TestHash(t *testing.T) {
	assert.EqualValues(t, 579, Fold(123456))
	assert.EqualValues(t, 579, Fold(-123456))
	assert.Zero(t, Fold(0))
	assert.EqualValues(t, uint64(1)<<63, Magnitude(math.MinInt64))
	assert.EqualValues(t, 3077, Fold(math.MinInt64))
	_, err := NewChainTable(0)
	assert.Error(t, err)
	_, err = NewChainTable(1000001)
	assert.Error(t, err)
	a, err := NewChainTable(3)
	require.NoError(t, err)
	b := NewCuckoo(1)
	var zero ChainTable
	assert.False(t, zero.Has(0))
	assert.False(t, zero.Remove(0))
	zero.Add(1)
	assert.True(t, zero.Has(1))
	var z Cuckoo
	assert.False(t, z.Has(1))
	require.NoError(t, z.Add(1))
	ref := map[int32]bool{}
	rng := rand.New(rand.NewSource(7))
	for _, v := range []int32{math.MinInt32, math.MaxInt32, 0, -1, 123456, 456123} {
		a.Add(v)
		require.NoError(t, b.Add(v))
		ref[v] = true
	}
	for k := 0; k < 900; k++ {
		v := rng.Int31n(600) - 300
		if rng.Intn(3) != 0 {
			a.Add(v)
			require.NoError(t, b.Add(v))
			ref[v] = true
		} else {
			assert.Equal(t, ref[v], a.Remove(v))
			assert.Equal(t, ref[v], b.Remove(v))
			delete(ref, v)
		}
		assert.Equal(t, ref[v], a.Has(v))
		assert.Equal(t, ref[v], b.Has(v))
		expected := make([]int32, 0, len(ref))
		for x := range ref {
			expected = append(expected, x)
		}
		sort.Slice(expected, func(i, j int) bool { return expected[i] < expected[j] })
		require.Equal(t, expected, a.Values())
		require.Equal(t, expected, b.Values())
	}
}

type persistent interface {
	Save(string, bool) error
	Load(string, bool) error
	Values() []int32
}

func TestSerialization(t *testing.T) {
	factories := map[string]func() (persistent, func(int32)){
		"Tree":       func() (persistent, func(int32)) { a := &Tree{}; return a, a.Insert },
		"ChainTable": func() (persistent, func(int32)) { a := &ChainTable{}; return a, a.Add },
		"Cuckoo": func() (persistent, func(int32)) {
			a := &Cuckoo{}
			return a, func(v int32) { require.NoError(t, a.Add(v)) }
		},
	}
	for name, newObj := range factories {
		t.Run(name, func(t *testing.T) {
			path := filepath.Join(t.TempDir(), "data")
			for _, bin := range []bool{false, true} {
				for _, populated := range []bool{false, true} {
					a, add := newObj()
					if populated {
						for _, v := range []int32{math.MinInt32, 0, math.MaxInt32, -8} {
							add(v)
						}
					}
					require.NoError(t, a.Save(path, bin))
					b, addB := newObj()
					addB(999)
					require.NoError(t, b.Load(path, bin))
					assert.Equal(t, a.Values(), b.Values())
					raw, err := os.ReadFile(path)
					require.NoError(t, err)
					// Binary truncation at every byte must fail, with rollback.
					if bin {
						for n := 0; n < len(raw); n++ {
							require.NoError(t, os.WriteFile(path, raw[:n], 0600))
							require.Error(t, b.Load(path, true))
							assert.Equal(t, a.Values(), b.Values())
						}
					}
					require.NoError(t, os.WriteFile(path, append(raw, 'X'), 0600))
					assert.Error(t, b.Load(path, bin))
					assert.Equal(t, a.Values(), b.Values())
					require.NoError(t, os.WriteFile(path, []byte("WRONG\n"), 0600))
					assert.Error(t, b.Load(path, bin))
					assert.Error(t, a.Save(filepath.Join(path, "missing"), bin))
					assert.Error(t, a.Load(filepath.Join(path, "missing"), bin))
				}
			}
		})
	}
}
func TestInvalidFiles(t *testing.T) {
	path := filepath.Join(t.TempDir(), "bad")
	for _, raw := range []string{"LR3/1 Tree\n-1\n", "LR3/1 Tree\n1000001\n", "LR3/1 Tree\nx\n", "LR3/1 Tree\n1\nx\n", "LR3/1 Tree\n1\n2147483648\n", "LR3/1 Tree\n1\n-2147483649\n"} {
		require.NoError(t, os.WriteFile(path, []byte(raw), 0600))
		a := Tree{}
		a.Insert(42)
		assert.Error(t, a.Load(path, false))
		assert.Equal(t, []int32{42}, a.Values())
	}
	assert.Error(t, writeFile(path, "Tree", make([]int32, 1000001), false))
}

type stringPersistent interface {
	Save(string, bool) error
	Load(string, bool) error
	Values() []string
}

func TestStringSerialization(t *testing.T) {
	factories := map[string]func() (stringPersistent, func(string)){
		"StringArray": func() (stringPersistent, func(string)) { a := &StringArray{}; return a, a.PushBack },
		"SinglyList":  func() (stringPersistent, func(string)) { a := &SinglyList{}; return a, a.PushBack },
		"DoublyList":  func() (stringPersistent, func(string)) { a := &DoublyList{}; return a, a.PushBack },
		"StackDS":     func() (stringPersistent, func(string)) { a := &StackDS{}; return a, a.Push },
		"QueueDS":     func() (stringPersistent, func(string)) { a := &QueueDS{}; return a, a.Push },
	}
	for name, newObj := range factories {
		t.Run(name, func(t *testing.T) {
			path := filepath.Join(t.TempDir(), "data")
			for _, bin := range []bool{false, true} {
				for _, populated := range []bool{false, true} {
					a, add := newObj()
					if populated {
						for _, v := range []string{"", "два слова", "\"quote\"", "line\nnext", "nul\x00byte", "123"} {
							add(v)
						}
					}
					require.NoError(t, a.Save(path, bin))
					b, addB := newObj()
					addB("old value")
					require.NoError(t, b.Load(path, bin))
					assert.Equal(t, a.Values(), b.Values())
					raw, err := os.ReadFile(path)
					require.NoError(t, err)
					// Binary truncation at every byte must fail, with rollback.
					if bin {
						for n := 0; n < len(raw); n++ {
							require.NoError(t, os.WriteFile(path, raw[:n], 0600))
							require.Error(t, b.Load(path, true))
							assert.Equal(t, a.Values(), b.Values())
						}
					}
					require.NoError(t, os.WriteFile(path, append(raw, 'X'), 0600))
					assert.Error(t, b.Load(path, bin))
					assert.Equal(t, a.Values(), b.Values())
					require.NoError(t, os.WriteFile(path, []byte("WRONG\n"), 0600))
					assert.Error(t, b.Load(path, bin))
					assert.Error(t, a.Save(filepath.Join(path, "missing"), bin))
					assert.Error(t, a.Load(filepath.Join(path, "missing"), bin))
				}
			}
		})
	}
}

func TestInvalidStrings(t *testing.T) {
	path := filepath.Join(t.TempDir(), "bad")
	for _, payload := range []string{"-1\n", "1000001\n", "x\n", "1\n16777217\n", "1\n-1\n", "1\n1\nx!", "1\nx\n"} {
		require.NoError(t, os.WriteFile(path, []byte("LR3S/1 StringArray\n"+payload), 0600))
		var a StringArray
		a.PushBack("keep")
		require.Error(t, a.Load(path, false))
		require.Equal(t, []string{"keep"}, a.Values())
	}
	require.Error(t, writeStrings(path, "StringArray", make([]string, 1000001), false))
	require.Error(t, writeStrings(path, "StringArray", []string{string(make([]byte, 16777217))}, true))
}
