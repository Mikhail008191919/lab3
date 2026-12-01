package ds

type StackDS struct{ top *sNode }

func (a *StackDS) Push(v string) { a.top = &sNode{v, a.top} }
func (a *StackDS) Pop() (string, bool) {
	if a.top == nil {
		return "", false
	}
	v := a.top.value
	a.top = a.top.next
	return v, true
}
func (a *StackDS) Empty() bool { return a.top == nil }
func (a *StackDS) Values() []string {
	out := make([]string, 0)
	for n := a.top; n != nil; n = n.next {
		out = append(out, n.value)
	}
	return out
}

func (a *StackDS) Save(path string, bin bool) error {
	return writeStrings(path, "StackDS", a.Values(), bin)
}
func (a *StackDS) Load(path string, bin bool) error {
	data, err := readStrings(path, "StackDS", bin)
	if err != nil {
		return err
	}
	var temp StackDS
	for i := len(data) - 1; i >= 0; i-- {
		temp.Push(data[i])
	}
	*a = temp
	return nil
}
