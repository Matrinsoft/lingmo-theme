import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

ApplicationWindow {
    visible: true
    width: 800
    height: 900
    title: "Lingmo Theme Viewer"

    ScrollView {
        anchors.fill: parent
        contentWidth: parent.width

        ColumnLayout {
            width: parent.width
            spacing: 16
            padding: 16

            GroupBox {
                title: "Color Palette"
                Layout.fillWidth: true
                GridLayout {
                    columns: 3
                    width: parent.width
                    Repeater {
                        model: {
                            var keys = Object.keys(colorPalette);
                            return keys.map(function(k) {
                                return { label: k, color: colorPalette[k] };
                            });
                        }
                        Rectangle {
                            Layout.preferredWidth: 120
                            Layout.preferredHeight: 40
                            color: modelData.color
                            border.color: "#ccc"
                            Text {
                                anchors.centerIn: parent
                                text: modelData.label
                                color: "#000"
                                font.pixelSize: 11
                            }
                        }
                    }
                }
            }

            GroupBox {
                title: "Typography"
                Layout.fillWidth: true
                ColumnLayout {
                    width: parent.width
                    Repeater {
                        model: fontRoles
                        RowLayout {
                            Layout.fillWidth: true
                            Text { text: modelData.name + ":"; width: 100 }
                            Text {
                                Layout.fillWidth: true
                                text: modelData.family + " " + modelData.pointSize + "pt w" + modelData.weight
                            }
                        }
                    }
                }
            }

            GroupBox {
                title: "Metrics"
                Layout.fillWidth: true
                ColumnLayout {
                    width: parent.width
                    Text { text: "Spacing: " + themeMetrics.spacing.join(" / ") }
                    Text { text: "Radius: " + themeMetrics.radius.join(" / ") }
                    Text { text: "Shadow (L2): " + themeMetrics.shadowLevel2 + "px blur" }
                    Text { text: "Anim (normal): " + themeMetrics.animNormal + "ms" }
                }
            }
        }
    }
}
