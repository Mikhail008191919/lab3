package ds

type QueueDS struct{ head, tail *sNode }

func (a *QueueDS) Push(v string) {
	n := &sNode{value: v}
	if a.tail == nil {
		a.head = n
	} else {
		a.tail.next = n
	}
	a.tail = n
}
func (a *QueueDS) Pop() (string, bool) {
	if a.head == nil {
		return "", false
	}
	v := a.head.value
	a.head = a.head.next
	if a.head == nil {
		a.tail = nil
	}
	return v, true
}
func (a *QueueDS) Empty() bool { return a.head == nil }
func (a *QueueDS) Values() []string {
	out := make([]string, 0)
	for n := a.head; n != nil; n = n.next {
		out = append(out, n.value)
	}
	return out
}

func (a *QueueDS) Save(path string, bin bool) error {
	return writeStrings(path, "QueueDS", a.Values(), bin)
}
func (a *QueueDS) Load(path string, bin bool) error {
	data, err := readStrings(path, "QueueDS", bin)
	if err != nil {
		return err
	}
	var temp QueueDS
	for _, v := range data {
		temp.Push(v)
	}
	*a = temp
	return nil
}
