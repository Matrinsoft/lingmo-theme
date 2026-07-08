import QtQml
import LingmoTheme 1.0

QtObject {
    readonly property var palette: Theme.palette
    readonly property var typography: Theme.typography
    readonly property var metrics: Theme.metrics

    property color accentColor: Theme.accentColor
    property int colorScheme: Theme.colorScheme
    property string themeName: Theme.themeName

    function shadow(elevation) {
        return Theme.shadow(elevation);
    }

    function animation(name) {
        return Theme.animation(name);
    }
}
