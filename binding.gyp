{
  "targets": [
    {
      "target_name": "monitor",
      "sources": ["main.cpp", "GetCPUName.cpp", "GetCPUUsage.cpp"],
      "dependencies": [
        "<!(node -p \"require('node-addon-api').targets\"):node_addon_api_except"
      ]
    }
  ]
}