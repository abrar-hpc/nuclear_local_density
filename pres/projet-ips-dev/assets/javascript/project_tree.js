var treeData = [
    {
        'text': 'Projet IPS-DEV',
        'state': { 'opened': true },
        'children': [
            {
                'text': 'data',
                'state': { 'opened': true },
                'children': [
                    {
                        'text': 'results',
                        'state': { 'opened': true },
                        'children': [
                            { 'text': 'output.png', 'icon': 'jstree-file' }
                        ]
                    },
                    { 'text': 'density3d.json', 'icon': 'jstree-custom-icon jstree-json-icon' },  // JSON file icon
                    { 'text': 'rho.arma', 'icon': 'jstree-file' },
                    { 'text': 'example.df3', 'icon': 'jstree-file' },
                ]
            },
            {
                'text': 'doc.html -> doc/html/index.html',
                'icon': 'jstree-file'
            },
            { 'text': 'Doxyfile', 'icon': 'jstree-custom-icon jstree-makefile-icon' },  // Makefile icon
            {
                'text': 'include',
                'state': { 'opened': true },
                'children': [
                    { 'text': 'basis.hpp', 'icon': 'jstree-custom-icon jstree-hpp-icon' },  // HPP icon
                    { 'text': 'density.hpp', 'icon': 'jstree-custom-icon jstree-hpp-icon' },  // HPP icon
                    { 'text': 'json.hpp', 'icon': 'jstree-custom-icon jstree-hpp-icon' },  // HPP icon
                    { 'text': 'poly.hpp', 'icon': 'jstree-custom-icon jstree-hpp-icon' }  // HPP icon
                ]
            },
            { 'text': 'main.py', 'icon': 'jstree-custom-icon jstree-python-icon' },  // Python file icon
            { 'text': 'Makefile', 'icon': 'jstree-custom-icon jstree-makefile-icon' },  // Makefile icon
            { 'text': 'notebook.ipynb', 'icon': 'jstree-custom-icon jstree-notebook-icon' },  // Jupyter Notebook icon
            {
                'text': 'src',
                'state': { 'opened': false },
                'children': [
                    { 'text': 'basis.cpp', 'icon': 'jstree-custom-icon jstree-cpp-icon' },  // C++ file icon
                    { 'text': 'density.cpp', 'icon': 'jstree-custom-icon jstree-cpp-icon' },  // C++ file icon
                    { 'text': 'poly.cpp', 'icon': 'jstree-custom-icon jstree-cpp-icon' },  // C++ file icon
                    { 'text': 'main.cpp', 'icon': 'jstree-custom-icon jstree-cpp-icon' }  // C++ file icon
                ]
            },
            {
                'text': 'tests',
                'state': { 'opened': false },
                'children': [
                    { 'text': 'polyUnitTest.cpp', 'icon': 'jstree-custom-icon jstree-cpp-icon' },  // C++ test file icon
                    { 'text': 'rPartUnitTest.cpp', 'icon': 'jstree-custom-icon jstree-cpp-icon' },  // C++ test file icon
                    { 'text': 'truncationUnitTest.cpp', 'icon': 'jstree-custom-icon jstree-cpp-icon' },  // C++ test file icon
                    { 'text': 'zPartUnitTest.cpp', 'icon': 'jstree-custom-icon jstree-cpp-icon' }  // C++ test file icon
                ]
            },
            {
                'text': 'pres',
                'state': { 'opened': false },
                'children': []
            },
            {
                'text': 'doc',
                'state': { 'opened': false },
                'children': []
            }
        ]
    }
];

// Initialize jsTree with the data
$('#file-tree').jstree({
    'core': {
        'data': treeData
    }
});
