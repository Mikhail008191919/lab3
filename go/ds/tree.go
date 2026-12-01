package ds

type treeNode struct {
	value       int32
	left, right *treeNode
}
type Tree struct{ root *treeNode }

func (a *Tree) Insert(v int32) {
	n := &treeNode{value: v}
	if a.root == nil {
		a.root = n
		return
	}
	q := []*treeNode{a.root}
	for i := 0; i < len(q); i++ {
		cur := q[i]
		if cur.left == nil {
			cur.left = n
			return
		}
		q = append(q, cur.left)
		if cur.right == nil {
			cur.right = n
			return
		}
		q = append(q, cur.right)
	}
}
func (a *Tree) Search(v int32) bool {
	if a.root == nil {
		return false
	}
	q := []*treeNode{a.root}
	for i := 0; i < len(q); i++ {
		n := q[i]
		if n.value == v {
			return true
		}
		if n.left != nil {
			q = append(q, n.left)
		}
		if n.right != nil {
			q = append(q, n.right)
		}
	}
	return false
}
func (a *Tree) IsComplete() bool {
	if a.root == nil {
		return true
	}
	q := []*treeNode{a.root}
	gap := false
	for i := 0; i < len(q); i++ {
		for _, child := range []*treeNode{q[i].left, q[i].right} {
			if child == nil {
				gap = true
			} else {
				if gap {
					return false
				}
				q = append(q, child)
			}
		}
	}
	return true
}
func (a *Tree) Values() []int32 {
	out := make([]int32, 0)
	if a.root == nil {
		return out
	}
	q := []*treeNode{a.root}
	for i := 0; i < len(q); i++ {
		n := q[i]
		out = append(out, n.value)
		if n.left != nil {
			q = append(q, n.left)
		}
		if n.right != nil {
			q = append(q, n.right)
		}
	}
	return out
}

func (a *Tree) Save(path string, bin bool) error { return writeFile(path, "Tree", a.Values(), bin) }
func (a *Tree) Load(path string, bin bool) error {
	data, err := readFile(path, "Tree", bin)
	if err != nil {
		return err
	}
	var temp Tree
	for _, v := range data {
		temp.Insert(v)
	}
	*a = temp
	return nil
}
