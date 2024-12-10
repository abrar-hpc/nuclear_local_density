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
                        'text': 'plots',
                        'state': { 'opened': false }
                    },
                    { 'text': 'psi_data.json', 'icon': 'jstree-custom-icon jstree-json-icon' }  // JSON file icon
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
                    { 'text': '1d_oscillator.hpp', 'icon': 'jstree-custom-icon jstree-hpp-icon' },  // HPP icon
                    { 'text': 'hermitePol.hpp', 'icon': 'jstree-custom-icon jstree-hpp-icon' },  // HPP icon
                    { 'text': 'json.hpp', 'icon': 'jstree-custom-icon jstree-hpp-icon' },  // HPP icon
                    { 'text': 'misc.hpp', 'icon': 'jstree-custom-icon jstree-hpp-icon' },  // HPP icon
                    { 'text': 'physical_constants.hpp', 'icon': 'jstree-custom-icon jstree-hpp-icon' },  // HPP icon
                    { 'text': 'project.hpp', 'icon': 'jstree-custom-icon jstree-hpp-icon' }  // HPP icon
                ]
            },
            { 'text': 'main.py', 'icon': 'jstree-custom-icon jstree-python-icon' },  // Python file icon
            { 'text': 'Makefile', 'icon': 'jstree-custom-icon jstree-makefile-icon' },  // Makefile icon
            {
                'text': 'misc',
                'state': { 'opened': false },
                'children': [
                    { 'text': 'animator.py', 'icon': 'jstree-custom-icon jstree-python-icon' },  // Python file icon
                    { 'text': '__init__.py', 'icon': 'jstree-custom-icon jstree-python-icon' }  // Python file icon
                ]
            },
            { 'text': 'notebook.ipynb', 'icon': 'jstree-custom-icon jstree-notebook-icon' },  // Jupyter Notebook icon
            {
                'text': 'src',
                'state': { 'opened': false },
                'children': [
                    { 'text': '1d_oscillator.cpp', 'icon': 'jstree-custom-icon jstree-cpp-icon' },  // C++ file icon
                    { 'text': 'hermitePol.cpp', 'icon': 'jstree-custom-icon jstree-cpp-icon' },  // C++ file icon
                    { 'text': 'main.cpp', 'icon': 'jstree-custom-icon jstree-cpp-icon' },  // C++ file icon
                    { 'text': 'misc.cpp', 'icon': 'jstree-custom-icon jstree-cpp-icon' },  // C++ file icon
                    { 'text': 'project.cpp', 'icon': 'jstree-custom-icon jstree-cpp-icon' }  // C++ file icon
                ]
            },
            {
                'text': 'tests',
                'state': { 'opened': false },
                'children': [
                    { 'text': 'test_1d_oscillator.cpp', 'icon': 'jstree-custom-icon jstree-cpp-icon' },  // C++ test file icon
                    { 'text': 'test_hermitePol.cpp', 'icon': 'jstree-custom-icon jstree-cpp-icon' },  // C++ test file icon
                    { 'text': 'test_misc.cpp', 'icon': 'jstree-custom-icon jstree-cpp-icon' }  // C++ test file icon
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
