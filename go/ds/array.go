package ds

// StringArray сам увеличивает буфер при заполнении.
type StringArray struct {
	data []string
	size int
}

func (a *StringArray) grow() {
	n := len(a.data) * 2
	if n == 0 {
		n = 4
	}
	b := make([]string, n)
	copy(b, a.data)
	a.data = b
}
func (a *StringArray) PushBack(v string) {
	if a.size == len(a.data) {
		a.grow()
	}
	a.data[a.size] = v
	a.size++
}
func (a *StringArray) Insert(i int, v string) bool {
	if i < 0 || i > a.size {
		return false
	}
	if a.size == len(a.data) {
		a.grow()
	}
	copy(a.data[i+1:], a.data[i:a.size])
	a.data[i] = v
	a.size++
	return true
}
func (a *StringArray) Get(i int) (string, bool) {
	if i < 0 || i >= a.size {
		return "", false
	}
	return a.data[i], true
}
func (a *StringArray) Set(i int, v string) bool {
	if i < 0 || i >= a.size {
		return false
	}
	a.data[i] = v
	return true
}
func (a *StringArray) Remove(i int) bool {
	if i < 0 || i >= a.size {
		return false
	}
	copy(a.data[i:], a.data[i+1:a.size])
	a.size--
	a.data[a.size] = ""
	return true
}
func (a *StringArray) Length() int { return a.size }
func (a *StringArray) Values() []string {
	out := make([]string, a.size)
	copy(out, a.data[:a.size])
	return out
}

func (a *StringArray) Save(path string, bin bool) error {
	return writeStrings(path, "StringArray", a.Values(), bin)
}
func (a *StringArray) Load(path string, bin bool) error {
	data, err := readStrings(path, "StringArray", bin)
	if err != nil {
		return err
	}
	var temp StringArray
	for _, v := range data {
		temp.PushBack(v)
	}
	*a = temp
	return nil
}
