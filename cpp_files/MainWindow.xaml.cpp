<Window
    x:Class="C__MandelbratDrawing.MainWindow"
    xmlns="http://schemas.microsoft.com/winfx/2006/xaml/presentation"
    xmlns:x="http://schemas.microsoft.com/winfx/2006/xaml"
    xmlns:local="using:C__MandelbratDrawing"
    xmlns:d="http://schemas.microsoft.com/expression/blend/2008"
    xmlns:mc="http://schemas.openxmlformats.org/markup-compatibility/2006"
    mc:Ignorable="d"
    Title="C++MandelbratDrawing"
    Loaded="MainWindow_Loaded">

    <Grid>
        <Grid.RowDefinitions>
            <RowDefinition Height="Auto"/>
            <RowDefinition Height="*"/>
        </Grid.RowDefinitions>

        <StackPanel Orientation="Horizontal" Grid.Row="0" Margin="10">
            <ComboBox x:Name="EngineComboBox" Header="Select Engine" Width="250" SelectionChanged="EngineComboBox_SelectionChanged"/>
            <Button x:Name="RenderButton" Content="Render" Click="RenderButton_Click" Margin="10,0,0,0"/>
        </StackPanel>

        <Image x:Name="FractalImage" Grid.Row="1" Stretch="Uniform"/>
    </Grid>
</Window>
