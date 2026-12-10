# Viewport launch evidence

The portable build produced by [run 48446146545](https://github.com/Ding-Ding-Projects/BambuStudio/actions/runs/48446146545) at source `49fabdfa1b9e8e2a3281efbc67e5795e47d4af33` opened on a named hidden Windows desktop. Its application profile was task-owned. The WebView helper used the existing local cache, so full profile isolation is not established. The app was closed normally after discarding the test cube; an unverified WebView helper was left untouched.

The [home image](initial.png) and [Prepare image](loaded.png) are native window captures. The [canvas image](canvas.png) is the real next OpenGL frame requested through the layout probe. The latter shows `cube.stl`, one object and 12 faces. The [receipt](visual-evidence.json) contains hashes, dimensions and limitations. Images were inspected for user data.

This verifies launch and rendering of the fixture only. It does not measure responsiveness, establish a before-and-after improvement, or compare this build with the official release. The prior local build was deliberately interrupted after the hosted native build succeeded; it has no local build verdict.
