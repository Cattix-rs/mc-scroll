#Requires AutoHotkey v2.0
#SingleInstance Force

isscrolling := false

F5:: {
    global isscrolling
    if (isscrolling)
        return
    isscrolling := true
    TrayTip "Auto Scroll", "Scrolling ON", 1
    Loop {
        if (!isscrolling)
            break
        Send "{WheelUp}"
        Sleep 10
    }
}

F8:: {
    global isscrolling
    isscrolling := false
    TrayTip "Auto Scroll", "Scrolling OFF", 1
}

F9:: {
    global isscrolling
    isscrolling := false
    TrayTip "Auto Scroll", "Shutting down", 1
    ExitApp
}

