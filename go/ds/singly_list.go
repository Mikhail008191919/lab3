package ds

type sNode struct {
	value string
	next  *sNode
}
type SinglyList struct {
	head, tail *sNode
	size       int
}

func (a *SinglyList) PushFront(v string) {
	n := &sNode{v, a.head}
	a.head = n
	if a.tail == nil {
		a.tail = n
	}
	a.size++
}
func (a *SinglyList) PushBack(v string) {
	n := &sNode{value: v}
	if a.tail == nil {
		a.head = n
	} else {
		a.tail.next = n
	}
	a.tail = n
	a.size++
}
func (a *SinglyList) PopFront() bool {
	if a.head == nil {
		return false
	}
	a.head = a.head.next
	a.size--
	if a.head == nil {
		a.tail = nil
	}
	return true
}
func (a *SinglyList) PopBack() bool {
	if a.head == nil {
		return false
	}
	if a.head == a.tail {
		return a.PopFront()
	}
	n := a.head
	for n.next != a.tail {
		n = n.next
	}
	a.tail = n
	n.next = nil
	a.size--
	return true
}
func (a *SinglyList) InsertBefore(target, v string) bool {
	if a.head == nil {
		return false
	}
	if a.head.value == target {
		a.PushFront(v)
		return true
	}
	n := a.head
	for n.next != nil && n.next.value != target {
		n = n.next
	}
	if n.next == nil {
		return false
	}
	n.next = &sNode{v, n.next}
	a.size++
	return true
}
func (a *SinglyList) InsertAfter(target, v string) bool {
	for n := a.head; n != nil; n = n.next {
		if n.value == target {
			n.next = &sNode{v, n.next}
			if a.tail == n {
				a.tail = n.next
			}
			a.size++
			return true
		}
	}
	return false
}
func (a *SinglyList) RemoveValue(v string) bool {
	if a.head == nil {
		return false
	}
	if a.head.value == v {
		return a.PopFront()
	}
	n := a.head
	for n.next != nil && n.next.value != v {
		n = n.next
	}
	if n.next == nil {
		return false
	}
	if n.next == a.tail {
		a.tail = n
	}
	n.next = n.next.next
	a.size--
	return true
}
func (a *SinglyList) EraseAfter(v string) bool {
	for n := a.head; n != nil; n = n.next {
		if n.value == v {
			if n.next == nil {
				return false
			}
			if n.next == a.tail {
				a.tail = n
			}
			n.next = n.next.next
			a.size--
			return true
		}
	}
	return false
}
func (a *SinglyList) EraseBefore(v string) bool {
	if a.head == nil || a.head.value == v {
		return false
	}
	var prev *sNode
	cur := a.head
	for cur.next != nil && cur.next.value != v {
		prev = cur
		cur = cur.next
	}
	if cur.next == nil {
		return false
	}
	if prev == nil {
		return a.PopFront()
	}
	prev.next = cur.next
	a.size--
	return true
}
func (a *SinglyList) Contains(v string) bool {
	for n := a.head; n != nil; n = n.next {
		if n.value == v {
			return true
		}
	}
	return false
}
func (a *SinglyList) Get(i int) (string, bool) {
	if i < 0 || i >= a.size {
		return "", false
	}
	n := a.head
	for j := 0; j < i; j++ {
		n = n.next
	}
	return n.value, true
}
func (a *SinglyList) Length() int { return a.size }
func (a *SinglyList) Values() []string {
	out := make([]string, 0, a.size)
	for n := a.head; n != nil; n = n.next {
		out = append(out, n.value)
	}
	return out
}

func (a *SinglyList) Save(path string, bin bool) error {
	return writeStrings(path, "SinglyList", a.Values(), bin)
}
func (a *SinglyList) Load(path string, bin bool) error {
	data, err := readStrings(path, "SinglyList", bin)
	if err != nil {
		return err
	}
	var temp SinglyList
	for _, v := range data {
		temp.PushBack(v)
	}
	*a = temp
	return nil
}
