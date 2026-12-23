<?xml version='1.0' encoding='UTF-8' standalone='yes' ?>
<tagfile doxygen_version="1.16.1" doxygen_gitid="669aeeefca743c148e2d935b3d3c69535c7491e6">
  <compound kind="struct">
    <name>jsn::frame</name>
    <filename>structjsn_1_1frame.html</filename>
    <member kind="variable">
      <type>int</type>
      <name>height</name>
      <anchorfile>structjsn_1_1frame.html</anchorfile>
      <anchor>ad990ef8ee5972f9875391f61be47abbd</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>std::uint8_t *</type>
      <name>pixels</name>
      <anchorfile>structjsn_1_1frame.html</anchorfile>
      <anchor>a8caddcd40b617abb2f313d28b238b51a</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>int</type>
      <name>stride</name>
      <anchorfile>structjsn_1_1frame.html</anchorfile>
      <anchor>af16c3eb018905559d42ce331b596e5f5</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>int</type>
      <name>width</name>
      <anchorfile>structjsn_1_1frame.html</anchorfile>
      <anchor>a003c41a376884c9a64fc0785b5bc623a</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="struct">
    <name>jsn::kernel</name>
    <filename>structjsn_1_1kernel.html</filename>
    <member kind="variable">
      <type>int</type>
      <name>count</name>
      <anchorfile>structjsn_1_1kernel.html</anchorfile>
      <anchor>a0de17405425ddb06963389cebbee9a70</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>int</type>
      <name>inputs</name>
      <anchorfile>structjsn_1_1kernel.html</anchorfile>
      <anchor>aba232800fdc374347a75dcf6de4a5cd2</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>char const  *</type>
      <name>isa</name>
      <anchorfile>structjsn_1_1kernel.html</anchorfile>
      <anchor>aa6a735ade8c5a99b4355f96c5f5fb29e</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>char const  *</type>
      <name>name</name>
      <anchorfile>structjsn_1_1kernel.html</anchorfile>
      <anchor>a6d75e3d12f92bbec13b71e74610b775f</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>param const  *</type>
      <name>params</name>
      <anchorfile>structjsn_1_1kernel.html</anchorfile>
      <anchor>a2fd6dc8afb75f4c5402aa14db00b20da</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>void(*</type>
      <name>process</name>
      <anchorfile>structjsn_1_1kernel_aba48738e69699c10c551b389efc7320c.html</anchorfile>
      <anchor>aba48738e69699c10c551b389efc7320c</anchor>
      <arglist>)(frame const *in, frame *out, param const *params)</arglist>
    </member>
    <member kind="variable">
      <type>int</type>
      <name>version</name>
      <anchorfile>structjsn_1_1kernel.html</anchorfile>
      <anchor>a3001eeb6df1176cc889e2d2191fe4e2b</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="class">
    <name>jsn::library</name>
    <filename>classjsn_1_1library.html</filename>
    <member kind="function">
      <type>kernel const *</type>
      <name>description</name>
      <anchorfile>classjsn_1_1library_af76997603972407a6ad478673e0762b7.html</anchorfile>
      <anchor>af76997603972407a6ad478673e0762b7</anchor>
      <arglist>() const noexcept</arglist>
    </member>
    <member kind="function">
      <type></type>
      <name>library</name>
      <anchorfile>classjsn_1_1library.html</anchorfile>
      <anchor>a9eed5d941efb9d9fda208b069c2aa637</anchor>
      <arglist>() noexcept=default</arglist>
    </member>
    <member kind="function">
      <type></type>
      <name>library</name>
      <anchorfile>classjsn_1_1library.html</anchorfile>
      <anchor>a366455543ecda4b53049bf2de6e74b6e</anchor>
      <arglist>(library &amp;&amp;other) noexcept</arglist>
    </member>
    <member kind="function">
      <type></type>
      <name>library</name>
      <anchorfile>classjsn_1_1library_ad698b559788a94997c97e83ad7abe59f.html</anchorfile>
      <anchor>ad698b559788a94997c97e83ad7abe59f</anchor>
      <arglist>(std::filesystem::path const &amp;file)</arglist>
    </member>
    <member kind="function">
      <type></type>
      <name>operator bool</name>
      <anchorfile>classjsn_1_1library.html</anchorfile>
      <anchor>a1268cf3f0aa742669b6392b2aee71151</anchor>
      <arglist>() const noexcept</arglist>
    </member>
    <member kind="function">
      <type>library &amp;</type>
      <name>operator=</name>
      <anchorfile>classjsn_1_1library.html</anchorfile>
      <anchor>abb90dbc7d32791a300a827c7d4d38fc8</anchor>
      <arglist>(library &amp;&amp;other) noexcept</arglist>
    </member>
    <member kind="function">
      <type>load_status</type>
      <name>status</name>
      <anchorfile>classjsn_1_1library.html</anchorfile>
      <anchor>adb297fe861d4a489698d3972758fddf1</anchor>
      <arglist>() const noexcept</arglist>
    </member>
    <member kind="function">
      <type></type>
      <name>~library</name>
      <anchorfile>classjsn_1_1library.html</anchorfile>
      <anchor>a94ce0b99087dac1411964d0a383cb066</anchor>
      <arglist>()</arglist>
    </member>
  </compound>
  <compound kind="struct">
    <name>jsn::param</name>
    <filename>structjsn_1_1param.html</filename>
    <member kind="variable">
      <type>double</type>
      <name>max</name>
      <anchorfile>structjsn_1_1param.html</anchorfile>
      <anchor>a62d21fb3f4a4b82afa826bd7c7f14eb6</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>double</type>
      <name>min</name>
      <anchorfile>structjsn_1_1param.html</anchorfile>
      <anchor>afcdf236c498ab26612fc4160d84c88e1</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>char const  *</type>
      <name>name</name>
      <anchorfile>structjsn_1_1param.html</anchorfile>
      <anchor>a9e4ed8354ace92fca9064676ca39069e</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>double</type>
      <name>value</name>
      <anchorfile>structjsn_1_1param.html</anchorfile>
      <anchor>acd2c3cb45e867b29b72f7e5e7fe6d7bb</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="namespace">
    <name>jsn</name>
    <filename>namespacejsn.html</filename>
    <class kind="struct">jsn::frame</class>
    <class kind="struct">jsn::kernel</class>
    <class kind="class">jsn::library</class>
    <class kind="struct">jsn::param</class>
    <member kind="enumeration">
      <type></type>
      <name>load_status</name>
      <anchorfile>group__jitsuen__loader_gabaf4ca45a7a3962c921f13cef3ebb4a9.html</anchorfile>
      <anchor>gabaf4ca45a7a3962c921f13cef3ebb4a9</anchor>
      <arglist></arglist>
      <enumvalue file="group__jitsuen__loader_gabaf4ca45a7a3962c921f13cef3ebb4a9.html" anchor="ggabaf4ca45a7a3962c921f13cef3ebb4a9a2430fe39e225818bd957ed4cb53eb770">loaded</enumvalue>
      <enumvalue file="group__jitsuen__loader_gabaf4ca45a7a3962c921f13cef3ebb4a9.html" anchor="ggabaf4ca45a7a3962c921f13cef3ebb4a9a2d118b2e0860f169b66dac15489420eb">no_library</enumvalue>
      <enumvalue file="group__jitsuen__loader_gabaf4ca45a7a3962c921f13cef3ebb4a9.html" anchor="ggabaf4ca45a7a3962c921f13cef3ebb4a9a2bbf61b128464299a84ba3921dfd0883">no_description</enumvalue>
      <enumvalue file="group__jitsuen__loader_gabaf4ca45a7a3962c921f13cef3ebb4a9.html" anchor="ggabaf4ca45a7a3962c921f13cef3ebb4a9adb458540518d82d3cb8ace4f1bc4eb33">wrong_version</enumvalue>
    </member>
    <member kind="variable">
      <type>constexpr int</type>
      <name>interface_version</name>
      <anchorfile>group__jitsuen__interface__version_ga47c056d632282ca06ab8296c91aaa63a.html</anchorfile>
      <anchor>ga47c056d632282ca06ab8296c91aaa63a</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>constexpr std::string_view</type>
      <name>version</name>
      <anchorfile>namespacejsn.html</anchorfile>
      <anchor>ae60b8083e78de1225267e442bbae047d</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>jitsuen_jsn_isa</name>
    <title>JSN_ISA</title>
    <filename>group__jitsuen__jsn__isa.html</filename>
    <member kind="define">
      <type>#define</type>
      <name>JSN_ISA</name>
      <anchorfile>group__jitsuen__jsn__isa_gab550887a2d77d6bd3b9db2d96708dcfb.html</anchorfile>
      <anchor>gab550887a2d77d6bd3b9db2d96708dcfb</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>jitsuen_jsn_kernel</name>
    <title>JSN_KERNEL</title>
    <filename>group__jitsuen__jsn__kernel.html</filename>
    <member kind="define">
      <type>#define</type>
      <name>JSN_KERNEL</name>
      <anchorfile>group__jitsuen__jsn__kernel_ga2260fe8d0da821d42195b9229b46fd63.html</anchorfile>
      <anchor>ga2260fe8d0da821d42195b9229b46fd63</anchor>
      <arglist>(k)</arglist>
    </member>
  </compound>
  <compound kind="group">
    <name>jitsuen_kernels</name>
    <title>Kernel Interface</title>
    <filename>group__jitsuen__kernels.html</filename>
    <subgroup>jitsuen_jsn_isa</subgroup>
    <subgroup>jitsuen_jsn_kernel</subgroup>
    <subgroup>jitsuen_interface_version</subgroup>
    <class kind="struct">jsn::frame</class>
    <class kind="struct">jsn::kernel</class>
    <class kind="struct">jsn::param</class>
  </compound>
  <compound kind="group">
    <name>jitsuen_loader</name>
    <title>Kernel Loading</title>
    <filename>group__jitsuen__loader.html</filename>
    <class kind="class">jsn::library</class>
    <member kind="enumeration">
      <type></type>
      <name>jsn::load_status</name>
      <anchorfile>group__jitsuen__loader_gabaf4ca45a7a3962c921f13cef3ebb4a9.html</anchorfile>
      <anchor>gabaf4ca45a7a3962c921f13cef3ebb4a9</anchor>
      <arglist></arglist>
      <enumvalue file="group__jitsuen__loader_gabaf4ca45a7a3962c921f13cef3ebb4a9.html" anchor="ggabaf4ca45a7a3962c921f13cef3ebb4a9a2430fe39e225818bd957ed4cb53eb770">loaded</enumvalue>
      <enumvalue file="group__jitsuen__loader_gabaf4ca45a7a3962c921f13cef3ebb4a9.html" anchor="ggabaf4ca45a7a3962c921f13cef3ebb4a9a2d118b2e0860f169b66dac15489420eb">no_library</enumvalue>
      <enumvalue file="group__jitsuen__loader_gabaf4ca45a7a3962c921f13cef3ebb4a9.html" anchor="ggabaf4ca45a7a3962c921f13cef3ebb4a9a2bbf61b128464299a84ba3921dfd0883">no_description</enumvalue>
      <enumvalue file="group__jitsuen__loader_gabaf4ca45a7a3962c921f13cef3ebb4a9.html" anchor="ggabaf4ca45a7a3962c921f13cef3ebb4a9adb458540518d82d3cb8ace4f1bc4eb33">wrong_version</enumvalue>
    </member>
  </compound>
  <compound kind="group">
    <name>jitsuen_interface_version</name>
    <title>jsn::interface_version</title>
    <filename>group__jitsuen__interface__version.html</filename>
    <member kind="variable">
      <type>constexpr int</type>
      <name>jsn::interface_version</name>
      <anchorfile>group__jitsuen__interface__version_ga47c056d632282ca06ab8296c91aaa63a.html</anchorfile>
      <anchor>ga47c056d632282ca06ab8296c91aaa63a</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="page">
    <name>index</name>
    <title>JITSUEN</title>
    <filename>index.html</filename>
    <docanchor file="index.html" title="Getting started">start</docanchor>
    <docanchor file="index.html" title="Installing">install</docanchor>
  </compound>
</tagfile>
