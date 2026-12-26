#include "test_support.h"
#include "ege_head.h"
#include "ege_graph.h"
#include "ege/egecontrolbase.h"

#include <memory>

namespace ege
{
namespace
{

class ChildCountingControl : public egeControlBase
{
public:
    int children = 0;

    void onAddChild(egeControlBase*) override { ++children; }

    void onDelChild(egeControlBase*) override { --children; }
};

bool checkNoControls()
{
    const bool rootCleared  = EGE_CHECK(graph_setting.egectrl_root == nullptr);
    const bool focusCleared = EGE_CHECK(graph_setting.egectrl_focus == nullptr);
    if (!focusCleared) {
        // 断言保留失败；避免后续存活控件析构时沿悬空焦点遍历父链。
        graph_setting.egectrl_focus = nullptr;
    }
    return rootCleared && focusCleared;
}

void testDetachingSubtreeClearsDescendantFocus()
{
    EGE_CHECK(graph_setting.egectrl_root == nullptr);
    EGE_CHECK(graph_setting.egectrl_focus == nullptr);

    egeControlBase root;
    egeControlBase child;
    egeControlBase grandchild;
    EGE_CHECK(graph_setting.egectrl_root == &root);
    child.addchild(&grandchild);

    EGE_CHECK(child.parent() == &root);
    EGE_CHECK(grandchild.parent() == &child);
    graph_setting.egectrl_focus = &grandchild;

    EGE_CHECK(root.delchild(&child) == 1);
    EGE_CHECK(child.parent() == nullptr);
    EGE_CHECK(grandchild.parent() == &child);
    EGE_CHECK(graph_setting.egectrl_focus == nullptr);
}

void testReparentingPreservesReachableDescendantFocus()
{
    egeControlBase root;
    egeControlBase firstParent;
    egeControlBase secondParent;
    egeControlBase child;
    firstParent.addchild(&child);
    graph_setting.egectrl_focus = &child;

    secondParent.addchild(&firstParent);
    EGE_CHECK(firstParent.parent() == &secondParent);
    EGE_CHECK(child.parent() == &firstParent);
    EGE_CHECK(graph_setting.egectrl_focus == &child);

    graph_setting.egectrl_focus = nullptr;
}

void testDestroyingIntermediateControlPreservesReparentedFocus()
{
    egeControlBase  root;
    egeControlBase  child;
    egeControlBase* parent = new egeControlBase;
    parent->addchild(&child);
    graph_setting.egectrl_focus = &child;

    delete parent;
    EGE_CHECK(child.parent() == &root);
    EGE_CHECK(graph_setting.egectrl_focus == &child);

    graph_setting.egectrl_focus = nullptr;
}

void testDestroyingFocusedLeafRemovesParentReference()
{
    egeControlBase       root;
    ChildCountingControl parent;
    {
        egeControlBase leaf;
        parent.addchild(&leaf);
        EGE_CHECK_EQ(parent.children, 1);
        root.mouse(0, 0, mouse_msg_down);
        EGE_CHECK(graph_setting.egectrl_focus == &leaf);
    }

    EGE_CHECK_EQ(parent.children, 0);
    if (!EGE_CHECK(graph_setting.egectrl_focus == nullptr)) {
        // 已报告悬空焦点；清除后才能安全析构其余仍存活的控件。
        graph_setting.egectrl_focus = nullptr;
    }
    root.update();
}

void testDestroyingRootClearsStateAndAllowsRebuilding()
{
    for (int focusRoot = 0; focusRoot != 2; ++focusRoot) {
        std::cout << "destroy root with focus=" << (focusRoot ? "root" : "descendant") << std::endl;
        std::unique_ptr<ChildCountingControl> root(new ChildCountingControl);
        ChildCountingControl                  parent;
        egeControlBase                        leaf;
        parent.addchild(&leaf);
        EGE_CHECK_EQ(root->children, 1);
        EGE_CHECK_EQ(parent.children, 1);
        root->mouse(0, 0, mouse_msg_down);
        EGE_CHECK(graph_setting.egectrl_focus == &leaf);
        if (focusRoot) {
            graph_setting.egectrl_focus = root.get();
        }

        root.reset();
        const bool cleared = checkNoControls();
        EGE_CHECK(parent.parent() == nullptr);
        EGE_CHECK(leaf.parent() == &parent);
        EGE_CHECK_EQ(parent.children, 1);
        if (!cleared) {
            return;
        }

        {
            ChildCountingControl newRoot;
            egeControlBase       newLeaf;
            EGE_CHECK(graph_setting.egectrl_root == &newRoot);
            EGE_CHECK(newLeaf.parent() == &newRoot);
            EGE_CHECK_EQ(newRoot.children, 1);
            EGE_CHECK(parent.parent() == nullptr);
            newRoot.mouse(0, 0, mouse_msg_down);
            EGE_CHECK(graph_setting.egectrl_focus == &newLeaf);
            EGE_CHECK(newLeaf.iscapture());
        }
        if (!checkNoControls()) {
            return;
        }
    }
}

} // namespace
} // namespace ege

int main()
{
    void (* const cases[])() = {
        ege::testDetachingSubtreeClearsDescendantFocus,
        ege::testReparentingPreservesReachableDescendantFocus,
        ege::testDestroyingIntermediateControlPreservesReparentedFocus,
        ege::testDestroyingFocusedLeafRemovesParentReference,
        ege::testDestroyingRootClearsStateAndAllowsRebuilding,
    };
    for (auto test : cases) {
        if (!ege::checkNoControls()) {
            break;
        }
        test();
    }
    ege::checkNoControls();
    return ege_test::finish("EGE control focus contract");
}
