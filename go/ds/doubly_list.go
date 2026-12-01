package ds

type dNode struct {
	value      string
	prev, next *dNode
}
type DoublyList struct {
	head, tail *dNode
	size       int
}

func (a *DoublyList) PushFront(v string) {
	n := &dNode{value: v, next: a.head}
	if a.head == nil {
		a.tail = n
	} else {
		a.head.prev = n
	}
	a.head = n
	a.size++
}
func (a *DoublyList) PushBack(v string) {
	n := &dNode{value: v, prev: a.tail}
	if a.tail == nil {
		a.head = n
	} else {
		a.tail.next = n
	}
	a.tail = n
	a.size++
}
func (a *DoublyList) erase(n *dNode) bool {
	if n == nil {
		return false
	}
	if n.prev == nil {
		a.head = n.next
	} else {
		n.prev.next = n.next
	}
	if n.next == nil {
		a.tail = n.prev
	} else {
		n.next.prev = n.prev
	}
	a.size--
	return true
}
func (a *DoublyList) find(v string) *dNode {
	for n := a.head; n != nil; n = n.next {
		if n.value == v {
			return n
		}
	}
	return nil
}
func (a *DoublyList) PopFront() bool            { return a.erase(a.head) }
func (a *DoublyList) PopBack() bool             { return a.erase(a.tail) }
func (a *DoublyList) RemoveValue(v string) bool { return a.erase(a.find(v)) }
func (a *DoublyList) InsertBefore(target, v string) bool {
	n := a.find(target)
	if n == nil {
		return false
	}
	if n == a.head {
		a.PushFront(v)
		return true
	}
	x := &dNode{v, n.prev, n}
	n.prev.next = x
	n.prev = x
	a.size++
	return true
}
func (a *DoublyList) InsertAfter(target, v string) bool {
	n := a.find(target)
	if n == nil {
		return false
	}
	if n == a.tail {
		a.PushBack(v)
		return true
	}
	x := &dNode{v, n, n.next}
	n.next.prev = x
	n.next = x
	a.size++
	return true
}
func (a *DoublyList) EraseBefore(v string) bool {
	n := a.find(v)
	if n == nil {
		return false
	}
	return a.erase(n.prev)
}
func (a *DoublyList) EraseAfter(v string) bool {
	n := a.find(v)
	if n == nil {
		return false
	}
	return a.erase(n.next)
}
func (a *DoublyList) Contains(v string) bool { return a.find(v) != nil }
func (a *DoublyList) Length() int            { return a.size }
func (a *DoublyList) Get(i int) (string, bool) {
	if i < 0 || i >= a.size {
		return "", false
	}
	n := a.head
	for j := 0; j < i; j++ {
		n = n.next
	}
	return n.value, true
}
func (a *DoublyList) Values() []string {
	out := make([]string, 0, a.size)
	for n := a.head; n != nil; n = n.next {
		out = append(out, n.value)
	}
	return out
}
func (a *DoublyList) Reverse() []string {
	out := make([]string, 0, a.size)
	for n := a.tail; n != nil; n = n.prev {
		out = append(out, n.value)
	}
	return out
}

func (a *DoublyList) Save(path string, bin bool) error {
	return writeStrings(path, "DoublyList", a.Values(), bin)
}
func (a *DoublyList) Load(path string, bin bool) error {
	data, err := readStrings(path, "DoublyList", bin)
	if err != nil {
		return err
	}
	var temp DoublyList
	for _, v := range data {
		temp.PushBack(v)
	}
	*a = temp
	return nil
}
