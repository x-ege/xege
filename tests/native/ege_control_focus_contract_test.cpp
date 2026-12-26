#include "test_support.h"
#include "ege_head.h"
#include "ege_graph.h"
#include "ege/egecontrolbase.h"

#include <cstdlib>

namespace ege
{
namespace
{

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
    egeControlBase root;
    egeControlBase child;
    egeControlBase* parent = new egeControlBase;
    parent->addchild(&child);
    graph_setting.egectrl_focus = &child;

    delete parent;
    EGE_CHECK(child.parent() == &root);
    EGE_CHECK(graph_setting.egectrl_focus == &child);

    graph_setting.egectrl_focus = nullptr;
}

void testDestroyingFocusedLeafClearsParentReferences()
{
    EGE_CHECK(graph_setting.egectrl_root == nullptr);
    EGE_CHECK(graph_setting.egectrl_focus == nullptr);

    egeControlBase root;
    egeControlBase parent;
    {
        egeControlBase leaf;
        parent.addchild(&leaf);
        root.mouse(0, 0, mouse_msg_down | mouse_flag_left);
        EGE_CHECK(graph_setting.egectrl_focus == &leaf);
    }

    EGE_CHECK(graph_setting.egectrl_root == &root);
    EGE_CHECK(graph_setting.egectrl_focus == nullptr);
    EGE_CHECK(parent.parent() == &root);
    EGE_CHECK(!parent.m_childmap || static_cast<Set<egeControlBase*>*>(parent.m_childmap)->size() == 0);
    EGE_CHECK(!parent.m_childzorder || static_cast<Array<egeControlBase*>*>(parent.m_childzorder)->size() == 0);
    if (ege_test::failures()) {
        // The parent destructor could traverse a stale leaf.
        std::_Exit(EXIT_FAILURE);
    }
}

void testDestroyingRootAllowsIndependentTree()
{
    EGE_CHECK(graph_setting.egectrl_root == nullptr);
    EGE_CHECK(graph_setting.egectrl_focus == nullptr);

    egeControlBase* root = new egeControlBase;
    egeControlBase parent;
    egeControlBase child;
    parent.addchild(&child);
    root->mouse(0, 0, mouse_msg_down | mouse_flag_left);
    EGE_CHECK(graph_setting.egectrl_focus == &child);
    delete root;
    EGE_CHECK(graph_setting.egectrl_root == nullptr);
    EGE_CHECK(graph_setting.egectrl_focus == nullptr);
    EGE_CHECK(parent.parent() == nullptr);
    EGE_CHECK(child.parent() == &parent);
    if (ege_test::failures()) {
        // A new control would attach itself to a stale root.
        std::_Exit(EXIT_FAILURE);
    }

    egeControlBase newRoot;
    egeControlBase newChild;
    EGE_CHECK(graph_setting.egectrl_root == &newRoot);
    EGE_CHECK(newChild.parent() == &newRoot);
    newRoot.mouse(0, 0, mouse_msg_down | mouse_flag_left);
    EGE_CHECK(graph_setting.egectrl_focus == &newChild);
    EGE_CHECK(parent.parent() == nullptr);
    EGE_CHECK(child.parent() == &parent);
}

} // namespace
} // namespace ege

int main()
{
    ege::testDetachingSubtreeClearsDescendantFocus();
    ege::testReparentingPreservesReachableDescendantFocus();
    ege::testDestroyingIntermediateControlPreservesReparentedFocus();
    ege::testDestroyingFocusedLeafClearsParentReferences();
    ege::testDestroyingRootAllowsIndependentTree();
    EGE_CHECK(ege::graph_setting.egectrl_root == nullptr);
    EGE_CHECK(ege::graph_setting.egectrl_focus == nullptr);
    return ege_test::finish("EGE control focus contract");
}
