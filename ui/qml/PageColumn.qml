import QtQuick
import QtQuick.Layouts

// Root column of a scrolling page. Fills the page up to maxWidth and is
// centred beyond it, so on a wide window forms and text stay a readable width
// instead of stretching from edge to edge.
ColumnLayout {
    property int maxWidth: 900

    width: Math.min(parent.width, maxWidth)
    x: (parent.width - width) / 2
}
