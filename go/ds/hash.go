package ds

import (
	"fmt"
	"sort"
)

func Magnitude(n int64) uint64 {
	if n >= 0 {
		return uint64(n)
	}
	return uint64(-(n + 1)) + 1
}
func Fold(n int64) uint64 {
	v := Magnitude(n)
	var sum uint64
	for {
		sum += v % 1000
		v /= 1000
		if v == 0 {
			return sum
		}
	}
}

type chainNode struct {
	value int32
	next  *chainNode
}
type ChainTable struct{ buckets []*chainNode }

func NewChainTable(n int) (*ChainTable, error) {
	if n <= 0 || n > 1000000 {
		return nil, fmt.Errorf("invalid capacity")
	}
	return &ChainTable{make([]*chainNode, n)}, nil
}
func (a *ChainTable) init() {
	if len(a.buckets) == 0 {
		a.buckets = make([]*chainNode, 17)
	}
}
func (a *ChainTable) Has(v int32) bool {
	if len(a.buckets) == 0 {
		return false
	}
	for p := a.buckets[Fold(int64(v))%uint64(len(a.buckets))]; p != nil; p = p.next {
		if p.value == v {
			return true
		}
	}
	return false
}
func (a *ChainTable) Add(v int32) {
	a.init()
	if a.Has(v) {
		return
	}
	i := Fold(int64(v)) % uint64(len(a.buckets))
	a.buckets[i] = &chainNode{v, a.buckets[i]}
}
func (a *ChainTable) Remove(v int32) bool {
	if len(a.buckets) == 0 {
		return false
	}
	link := &a.buckets[Fold(int64(v))%uint64(len(a.buckets))]
	for *link != nil {
		if (*link).value == v {
			*link = (*link).next
			return true
		}
		link = &(*link).next
	}
	return false
}
func (a *ChainTable) Values() []int32 {
	out := make([]int32, 0)
	for _, head := range a.buckets {
		for p := head; p != nil; p = p.next {
			out = append(out, p.value)
		}
	}
	sort.Slice(out, func(i, j int) bool { return out[i] < out[j] })
	return out
}

type cell struct {
	key  int32
	used bool
}
type Cuckoo struct {
	first, second []cell
	keys          []int32
}

func NewCuckoo(n int) *Cuckoo {
	if n < 3 {
		n = 3
	}
	return &Cuckoo{first: make([]cell, n), second: make([]cell, n)}
}
func (a *Cuckoo) hash1(v int32) int { return int(Fold(int64(v)) % uint64(len(a.first))) }
func (a *Cuckoo) hash2(v int32) int {
	n := uint64(int64(v))
	return int((n*1315423911 + (n >> 7) + 7) % uint64(len(a.second)))
}
func (a *Cuckoo) Has(v int32) bool {
	if len(a.first) == 0 {
		return false
	}
	x, y := a.first[a.hash1(v)], a.second[a.hash2(v)]
	return x.used && x.key == v || y.used && y.key == v
}
func (a *Cuckoo) place(v int32) bool {
	trail := make([]*cell, 0, 2*len(a.first))
	first := true
	for i := 0; i < 2*len(a.first); i++ {
		var c *cell
		if first {
			c = &a.first[a.hash1(v)]
		} else {
			c = &a.second[a.hash2(v)]
		}
		if !c.used {
			*c = cell{v, true}
			return true
		}
		trail = append(trail, c)
		v, c.key = c.key, v
		first = !first
	}
	for i := len(trail) - 1; i >= 0; i-- {
		v, trail[i].key = trail[i].key, v
	}
	return false
}

// Add возвращает ошибку, если не удалось перестроить таблицу; данные сохраняются.
func (a *Cuckoo) Add(v int32) error {
	if len(a.first) == 0 {
		*a = *NewCuckoo(17)
	}
	if a.Has(v) {
		return nil
	}
	a.keys = append(a.keys, v)
	if a.place(v) {
		return nil
	}
	for n := len(a.first)*2 + 1; n <= 2000001; n = n*2 + 1 {
		temp := NewCuckoo(n)
		ok := true
		for _, k := range a.keys {
			if !temp.place(k) {
				ok = false
				break
			}
		}
		if ok {
			temp.keys = a.keys
			*a = *temp
			return nil
		}
	}
	a.keys = a.keys[:len(a.keys)-1]
	return fmt.Errorf("cannot rebuild cuckoo table")
}
func (a *Cuckoo) Remove(v int32) bool {
	if !a.Has(v) {
		return false
	}
	x := &a.first[a.hash1(v)]
	if x.used && x.key == v {
		x.used = false
	} else {
		a.second[a.hash2(v)].used = false
	}
	for i, k := range a.keys {
		if k == v {
			a.keys = append(a.keys[:i], a.keys[i+1:]...)
			break
		}
	}
	return true
}
func (a *Cuckoo) Values() []int32 {
	out := make([]int32, len(a.keys))
	copy(out, a.keys)
	sort.Slice(out, func(i, j int) bool { return out[i] < out[j] })
	return out
}

func (a *ChainTable) Save(path string, bin bool) error {
	return writeFile(path, "ChainTable", a.Values(), bin)
}
func (a *ChainTable) Load(path string, bin bool) error {
	data, err := readFile(path, "ChainTable", bin)
	if err != nil {
		return err
	}
	var temp ChainTable
	for _, v := range data {
		temp.Add(v)
	}
	*a = temp
	return nil
}

func (a *Cuckoo) Save(path string, bin bool) error { return writeFile(path, "Cuckoo", a.Values(), bin) }
func (a *Cuckoo) Load(path string, bin bool) error {
	data, err := readFile(path, "Cuckoo", bin)
	if err != nil {
		return err
	}
	var temp Cuckoo
	for _, v := range data {
		if err := temp.Add(v); err != nil {
			return err
		}
	}
	*a = temp
	return nil
}
